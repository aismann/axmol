/****************************************************************************
 Copyright (c) 2019-present Simdsoft Limited.

 https://axmol.dev/

 SPDX-License-Identifier: MIT
 ****************************************************************************/

#include "DrawNodeEx/DrawNodeEx.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <functional>
#include <unordered_map>
#include <vector>

#include "axmol/2d/ActionCatmullRom.h"
#include "axmol/base/Config.h"
#include "axmol/renderer/Renderer.h"
#include "axmol/renderer/ProgramManager.h"
#include "axmol/renderer/VertexLayoutManager.h"
#include "axmol/rhi/ProgramState.h"
#include "axmol/rhi/RHITypes.h"
#include "poly2tri/poly2tri.h"
#include "clipper2/clipper.h"

namespace ax
{

namespace
{
// Integer precision scale for Clipper2's Path64 (same approach axmol's own AutoPolygon uses).
constexpr double kClipperScale = 1024.0;

Clipper2Lib::Path64 toClipperPath(std::span<const Vec2> points)
{
    Clipper2Lib::Path64 path;
    path.reserve(points.size());
    for (auto& p : points)
        path.emplace_back(Clipper2Lib::Point64(static_cast<int64_t>(p.x * kClipperScale),
                                                static_cast<int64_t>(p.y * kClipperScale)));
    return path;
}

// Convexity test for a closed polygon span; mirrors DrawNode's isConvex() but works on a span.
bool isConvexSpan(std::span<const Vec2> verts)
{
    bool isPositive = false, isNegative = false;
    const size_t count = verts.size();
    for (size_t i = 0; i < count; ++i)
    {
        const Vec2& A = verts[i];
        const Vec2& B = verts[(i + 1) % count];
        const Vec2& C = verts[(i + 2) % count];

        const double cross = (double)(B.x - A.x) * (C.y - B.y) - (double)(B.y - A.y) * (C.x - B.x);
        if (cross > 0)
            isPositive = true;
        else if (cross < 0)
            isNegative = true;

        if (isPositive && isNegative)
            return false;
    }
    return true;
}

// Samples `segments` points around an (optionally elliptical, scaleX != scaleY) ring,
// starting at `angleRad` radians. Shared by the angle/segment/scale-aware drawCircle()/
// drawSolidCircle() overloads and drawPie().
void appendEllipseRing(const Vec2& center,
                        float radius,
                        float angleRad,
                        unsigned int segments,
                        float scaleX,
                        float scaleY,
                        std::vector<Vec2>& out)
{
    out.resize(segments);
    const float coef = 2.0f * static_cast<float>(M_PI) / static_cast<float>(segments);
    for (unsigned int i = 0; i < segments; ++i)
    {
        const float rad = static_cast<float>(i) * coef + angleRad;
        out[i] = Vec2(center.x + radius * cosf(rad) * scaleX, center.y + radius * sinf(rad) * scaleY);
    }
}

// Alternating inner/outer radius ring for drawStar()/drawSolidStar().
void appendStarRing(const Vec2& center, float radiusI, float radiusO, unsigned int segments, std::vector<Vec2>& out)
{
    out.clear();
    out.reserve(static_cast<size_t>(segments) * 2);
    const float coef = 2.0f * static_cast<float>(M_PI) / static_cast<float>(segments);
    const float half = coef * 0.5f;
    for (unsigned int a = 0; a < segments; ++a)
    {
        const float rad = static_cast<float>(a) * coef;
        out.emplace_back(center.x + cosf(rad) * radiusO, center.y + sinf(rad) * radiusO);
        out.emplace_back(center.x + cosf(rad + half) * radiusI, center.y + sinf(rad + half) * radiusI);
    }
}
}  // namespace

DrawNodeEx::DrawNodeEx() {}

DrawNodeEx::~DrawNodeEx()
{
    _triCommand.releasePSVL();
    _pointCommand.releasePSVL();
}

DrawNodeEx* DrawNodeEx::create()
{
    auto ret = new DrawNodeEx();
    if (ret->init())
    {
        ret->autorelease();
    }
    else
    {
        AX_SAFE_DELETE(ret);
    }
    return ret;
}

bool DrawNodeEx::init()
{
    updateShader();
    _geometryDirty = true;
    _pointsDirty   = true;
    return true;
}

void DrawNodeEx::updateShader()
{
    auto triProgram = axpm->getBuiltinProgram(rhi::ProgramType::POSITION_COLOR_LENGTH_TEXTURE);
    auto triPS       = new rhi::ProgramState(triProgram);
    _triCommand.setOwnPSVL(triPS, axvlm->getBuiltinVertexLayout(rhi::VertexLayoutKind::DrawNode),
                           RenderCommand::ADOPT_FLAG_PS);
    _triCommand.setPrimitiveType(CustomCommand::PrimitiveType::TRIANGLE);
    _triCommand.setDrawType(CustomCommand::DrawType::ELEMENT);

    auto pointProgram = axpm->getBuiltinProgram(rhi::ProgramType::POSITION_COLOR_TEXTURE_AS_POINTSIZE);
    auto pointPS       = new rhi::ProgramState(pointProgram);
    _pointCommand.setOwnPSVL(pointPS, axvlm->getBuiltinVertexLayout(rhi::VertexLayoutKind::DrawNode),
                             RenderCommand::ADOPT_FLAG_PS);
    _pointCommand.setPrimitiveType(CustomCommand::PrimitiveType::POINT);
    _pointCommand.setDrawType(CustomCommand::DrawType::ARRAY);
}

void DrawNodeEx::updateBlendState(CustomCommand& cmd)
{
    rhi::BlendDesc& blendDesc = cmd.blendDesc();
    blendDesc.blendEnabled    = true;
    if (_blendFunc == BlendFunc::ALPHA_NON_PREMULTIPLIED)
    {
        blendDesc.sourceRGBBlendFactor        = rhi::BlendFactor::SRC_ALPHA;
        blendDesc.destinationRGBBlendFactor   = rhi::BlendFactor::ONE_MINUS_SRC_ALPHA;
        blendDesc.sourceAlphaBlendFactor      = rhi::BlendFactor::SRC_ALPHA;
        blendDesc.destinationAlphaBlendFactor = rhi::BlendFactor::ONE_MINUS_SRC_ALPHA;
        setOpacityModifyRGB(false);
    }
    else
    {
        blendDesc.sourceRGBBlendFactor        = _blendFunc.src;
        blendDesc.destinationRGBBlendFactor   = _blendFunc.dst;
        blendDesc.sourceAlphaBlendFactor      = _blendFunc.src;
        blendDesc.destinationAlphaBlendFactor = _blendFunc.dst;
        setOpacityModifyRGB(true);
    }
}

void DrawNodeEx::updateUniforms(const SceneRenderState& state, const Mat4& transform, CustomCommand& cmd)
{
    auto pipelinePS     = cmd.unsafePS();
    const auto& matrixP = state.getViewProjectionMatrix();
    Mat4 matrixMVP      = matrixP * transform;
    auto mvpLocation    = pipelinePS->getUniformLocation("u_MVPMatrix");
    pipelinePS->setUniform(mvpLocation, matrixMVP.m, sizeof(matrixMVP.m));

    float alpha               = _displayedColor.a / 255.0f;
    auto alphaUniformLocation = pipelinePS->getUniformLocation("u_alpha");
    pipelinePS->setUniform(alphaUniformLocation, &alpha, sizeof(alpha));
}

void DrawNodeEx::updateBuffers()
{
    if (_geometryDirty)
    {
        _geometryDirty = false;
        if (_vertices.empty() || _indices.empty())
        {
            _triCommand.setVertexBuffer(nullptr);
            _triCommand.setIndexBuffer(nullptr, _triCommand.getIndexFormat());
            _triCommand.setIndexDrawInfo(0, 0);
        }
        else
        {
            if (_triCommand.getVertexCapacity() < _vertices.size())
                _triCommand.createVertexBuffer(sizeof(V2F_T2F_C4F), _vertices.size(),
                                               CustomCommand::BufferUsage::DYNAMIC);
            _triCommand.updateVertexBuffer(_vertices.data(), _vertices.size() * sizeof(V2F_T2F_C4F));

            const bool useShort = _vertices.size() <= 0xFFFFu;
            const auto fmt = useShort ? CustomCommand::IndexFormat::U_SHORT : CustomCommand::IndexFormat::U_INT;
            _triCommand.setIndexFormat(fmt);

            if (useShort)
            {
                _indexScratch16.resize(_indices.size());
                for (size_t i = 0; i < _indices.size(); ++i)
                    _indexScratch16[i] = static_cast<uint16_t>(_indices[i]);

                if (_triCommand.getIndexCapacity() < _indexScratch16.size())
                    _triCommand.createIndexBuffer(fmt, _indexScratch16.size(), CustomCommand::BufferUsage::DYNAMIC);
                _triCommand.updateIndexBuffer(_indexScratch16.data(), _indexScratch16.size() * sizeof(uint16_t));
            }
            else
            {
                if (_triCommand.getIndexCapacity() < _indices.size())
                    _triCommand.createIndexBuffer(fmt, _indices.size(), CustomCommand::BufferUsage::DYNAMIC);
                _triCommand.updateIndexBuffer(_indices.data(), _indices.size() * sizeof(uint32_t));
            }
            _triCommand.setIndexDrawInfo(0, _indices.size());
        }
    }

    if (_pointsDirty)
    {
        _pointsDirty = false;
        if (_points.empty())
        {
            _pointCommand.setVertexBuffer(nullptr);
        }
        else
        {
            if (_pointCommand.getVertexCapacity() < _points.size())
                _pointCommand.createVertexBuffer(sizeof(V2F_T2F_C4F), _points.size(),
                                                 CustomCommand::BufferUsage::DYNAMIC);
            _pointCommand.updateVertexBuffer(_points.data(), _points.size() * sizeof(V2F_T2F_C4F));
        }
        _pointCommand.setVertexDrawInfo(0, _points.size());
    }
}

void DrawNodeEx::draw(const SceneRenderState& state, const Mat4& transform, uint32_t flags)
{
    if (_geometryDirty || _pointsDirty)
        updateBuffers();

    if (_triCommand.getIndexDrawCount() > 0)
    {
        updateBlendState(_triCommand);
        updateUniforms(state, transform, _triCommand);
        _triCommand.init(_globalZOrder);
        state.getRenderer()->addCommand(&_triCommand);
    }

    if (_pointCommand.getVertexDrawCount() > 0)
    {
        updateBlendState(_pointCommand);
        updateUniforms(state, transform, _pointCommand);
        _pointCommand.init(_globalZOrder);
        state.getRenderer()->addCommand(&_pointCommand);
    }
}

void DrawNodeEx::clear()
{
    _vertices.clear();
    _indices.clear();
    _points.clear();
    _geometryDirty = true;
    _pointsDirty   = true;
}

uint32_t DrawNodeEx::addVertex(const Vec2& pos, const Vec2& normal, const Color& color)
{
    _vertices.push_back(V2F_T2F_C4F{pos, normal, color});
    _geometryDirty = true;
    return static_cast<uint32_t>(_vertices.size() - 1);
}

void DrawNodeEx::addTriangle(uint32_t i0, uint32_t i1, uint32_t i2)
{
    _indices.push_back(i0);
    _indices.push_back(i1);
    _indices.push_back(i2);
}

void DrawNodeEx::addQuad(uint32_t i0, uint32_t i1, uint32_t i2, uint32_t i3)
{
    addTriangle(i0, i1, i2);
    addTriangle(i0, i2, i3);
}

Vec2 DrawNodeEx::applyLocalTransform(const Vec2& p) const
{
    if (!_localTransformEnabled)
        return p;

    if (_localRotationRad == 0.0f)
        return Vec2(p.x * _localScale.x + _localPosition.x, p.y * _localScale.y + _localPosition.y);

    const float sinRot = sinf(_localRotationRad);
    const float cosRot = cosf(_localRotationRad);

    const float x = p.x - _localPivot.x;
    const float y = p.y - _localPivot.y;
    const float rx = x * cosRot + y * sinRot;
    const float ry = -x * sinRot + y * cosRot;

    return Vec2((rx + _localPivot.x) * _localScale.x + _localPosition.x,
                (ry + _localPivot.y) * _localScale.y + _localPosition.y);
}

std::span<const Vec2> DrawNodeEx::applyLocalTransform(std::span<const Vec2> points)
{
    if (!_localTransformEnabled)
        return points;

    _pointScratch.resize(points.size());
    for (size_t i = 0; i < points.size(); ++i)
        _pointScratch[i] = applyLocalTransform(points[i]);
    return std::span<const Vec2>(_pointScratch.data(), _pointScratch.size());
}

void DrawNodeEx::drawPoint(const Vec2& point, float pointSize, const Color& color)
{
    if (pointSize <= 0.0f)
        return;
    _points.push_back(V2F_T2F_C4F{applyLocalTransform(point), Vec2(pointSize, 0.0f), color});
    _pointsDirty = true;
}

void DrawNodeEx::drawPoints(std::span<const Vec2> points, float pointSize, const Color& color)
{
    if (pointSize <= 0.0f)
        return;
    points = applyLocalTransform(points);
    _points.reserve(_points.size() + points.size());
    for (auto& p : points)
        _points.push_back(V2F_T2F_C4F{p, Vec2(pointSize, 0.0f), color});
    _pointsDirty = true;
}

void DrawNodeEx::drawPoints(const Vec2* position, unsigned int numberOfPoints, float pointSize, const Color& color)
{
    drawPoints(std::span<const Vec2>(position, numberOfPoints), pointSize, color);
}

void DrawNodeEx::drawPoints(const Vec2* position, unsigned int numberOfPoints, const Color& color)
{
    drawPoints(std::span<const Vec2>(position, numberOfPoints), 1.0f, color);
}

void DrawNodeEx::drawQuadBezier(const Vec2& origin, const Vec2& control, const Vec2& destination,
                                unsigned int segments, const Color& color, float thickness)
{
    if (segments == 0)
        return;
    std::vector<Vec2> pts(segments + 1);
    float t = 0.0f;
    for (unsigned int i = 0; i < segments; ++i)
    {
        pts[i] = Vec2(powf(1.0f - t, 2.0f) * origin.x + 2.0f * (1.0f - t) * t * control.x + t * t * destination.x,
                      powf(1.0f - t, 2.0f) * origin.y + 2.0f * (1.0f - t) * t * control.y + t * t * destination.y);
        t += 1.0f / static_cast<float>(segments);
    }
    pts[segments] = destination;
    drawPoly(pts, false, color, thickness);
}

void DrawNodeEx::drawCubicBezier(const Vec2& origin, const Vec2& control1, const Vec2& control2,
                                 const Vec2& destination, unsigned int segments, const Color& color, float thickness)
{
    if (segments == 0)
        return;
    std::vector<Vec2> pts(segments + 1);
    float t = 0.0f;
    for (unsigned int i = 0; i < segments; ++i)
    {
        pts[i] = Vec2(powf(1.0f - t, 3.0f) * origin.x + 3.0f * powf(1.0f - t, 2.0f) * t * control1.x +
                          3.0f * (1.0f - t) * t * t * control2.x + t * t * t * destination.x,
                      powf(1.0f - t, 3.0f) * origin.y + 3.0f * powf(1.0f - t, 2.0f) * t * control1.y +
                          3.0f * (1.0f - t) * t * t * control2.y + t * t * t * destination.y);
        t += 1.0f / static_cast<float>(segments);
    }
    pts[segments] = destination;
    drawPoly(pts, false, color, thickness);
}

// Ports DrawNode::_drawSegment's proven round/square-cap-via-shader-discard technique
// (see positionColorLengthTexture_fs.hlsl: fragments beyond texCoord length 1 are discarded),
// but shares the 4 body-edge vertices with the end caps via indices instead of writing every
// triangle corner out in full - roughly half the vertex payload for the common capped case.
void DrawNodeEx::buildThickLine(const Vec2& a,
                                const Vec2& b,
                                const Color& color,
                                float thickness,
                                EndStyle capStart,
                                EndStyle capEnd)
{
    if (color.a <= 0.0f || thickness <= 0.0f)
        return;
    if (a == b)
        return;

    const float width = thickness * _thicknessScale * 0.25f;

    Vec2 n  = (b - a).getPerp().getNormalized();
    Vec2 t  = n.getPerp();
    Vec2 nw = n * width;
    Vec2 tw = t * width;

    Vec2 v0 = b - (nw + tw);
    Vec2 v1 = b + (nw - tw);
    Vec2 v2 = b - nw;
    Vec2 v3 = b + nw;
    Vec2 v4 = a - nw;
    Vec2 v5 = a + nw;
    Vec2 v6 = a - (nw - tw);
    Vec2 v7 = a + (nw + tw);

    uint32_t iv2 = addVertex(v2, -n, color);
    uint32_t iv3 = addVertex(v3, n, color);
    uint32_t iv4 = addVertex(v4, -n, color);
    uint32_t iv5 = addVertex(v5, n, color);

    // Body quad (two triangles).
    addTriangle(iv3, iv4, iv2);
    addTriangle(iv3, iv4, iv5);

    if (capEnd != EndStyle::Butt)
    {
        Vec2 texV0 = (capEnd == EndStyle::Round) ? -(n + t) : Vec2::zero;
        Vec2 texV1 = (capEnd == EndStyle::Round) ? (n - t) : Vec2::zero;
        uint32_t iv0 = addVertex(v0, texV0, color);
        uint32_t iv1 = addVertex(v1, texV1, color);
        addTriangle(iv0, iv1, iv2);
        addTriangle(iv3, iv1, iv2);
    }

    if (capStart != EndStyle::Butt)
    {
        Vec2 texV6 = (capStart == EndStyle::Round) ? (t - n) : Vec2::zero;
        Vec2 texV7 = (capStart == EndStyle::Round) ? (t + n) : Vec2::zero;
        uint32_t iv6 = addVertex(v6, texV6, color);
        uint32_t iv7 = addVertex(v7, texV7, color);
        addTriangle(iv6, iv4, iv5);
        addTriangle(iv6, iv7, iv5);
    }
}

// Single, correct miter-join stroke for a CLOSED ring (polygon/rect/circle outlines),
// with a miter-limit clamp to avoid spikes on sharp corners. Unlike DrawNode, there is no
// separate "fast path" keyed off an exact `thickness == 1.0f` comparison - one algorithm
// handles every thickness. Note: `thickness` here is the total stroke width.
void DrawNodeEx::buildStrokeRing(std::span<const Vec2> pointsIn, const Color& color, float thickness)
{
    if (color.a <= 0.0f || thickness <= 0.0f)
        return;

    size_t count = pointsIn.size();
    if (count >= 2 && pointsIn[0] == pointsIn[count - 1])
        --count;  // caller passed an explicit closing point

    if (count < 2)
        return;

    if (count == 2)
    {
        buildThickLine(pointsIn[0], pointsIn[1], color, thickness, EndStyle::Round, EndStyle::Round);
        return;
    }

    buildOffsetStroke(pointsIn.subspan(0, count), color, thickness, /*closed*/ true, EndStyle::Round);
}

// Builds non-overlapping stroke geometry by offsetting `pointsIn` with Clipper2's path-offset
// engine instead of hand-rolled miter math: Clipper2 unions internally as it offsets, which is
// what lets overlapping/self-intersecting input (a closed ring with a bowtie self-intersection,
// a polyline whose segments cross) merge into one clean outline instead of independently
// overlapping, double-blending triangles. A closed ring's offset normally comes back as an
// outer boundary plus an inner hole; PolyTree64 preserves that parent/hole structure, which is
// why the result is triangulated hole-aware (via poly2tri's AddHole) rather than treated as a
// flat list of equally-filled contours.
void DrawNodeEx::buildOffsetStroke(std::span<const Vec2> pointsIn,
                                    const Color& color,
                                    float thickness,
                                    bool closed,
                                    EndStyle capStyle)
{
    if (color.a <= 0.0f || thickness <= 0.0f || pointsIn.size() < 2)
        return;

    const float halfWidth = thickness * _thicknessScale * 0.5f;

    Clipper2Lib::EndType endType = Clipper2Lib::EndType::Joined;
    if (!closed)
    {
        switch (capStyle)
        {
        case EndStyle::Square:
            endType = Clipper2Lib::EndType::Square;
            break;
        case EndStyle::Butt:
            endType = Clipper2Lib::EndType::Butt;
            break;
        default:
            endType = Clipper2Lib::EndType::Round;
            break;
        }
    }

    Clipper2Lib::ClipperOffset co;
    co.AddPath(toClipperPath(pointsIn), Clipper2Lib::JoinType::Miter, endType);

    Clipper2Lib::PolyTree64 solution;
    co.Execute(static_cast<double>(halfWidth) * kClipperScale, solution);

    // Every direct child of a PolyPath64 node is an outer (filled) contour; that child's own
    // children are holes cut from it. Recurse into a hole's children too, in case Clipper2
    // ever nests an "island" polygon back inside a hole.
    std::function<void(const Clipper2Lib::PolyPath64&)> triangulateChildren =
        [&](const Clipper2Lib::PolyPath64& node) {
            for (auto& child : node)
            {
                auto& outerPoly = child->Polygon();
                if (outerPoly.size() < 3)
                    continue;

                std::vector<p2t::Point> outerStorage;
                outerStorage.reserve(outerPoly.size());
                std::vector<p2t::Point*> outerPts;
                outerPts.reserve(outerPoly.size());
                for (auto& p : outerPoly)
                    outerPts.push_back(&outerStorage.emplace_back(static_cast<double>(p.x) / kClipperScale,
                                                                   static_cast<double>(p.y) / kClipperScale));

                p2t::CDT cdt(outerPts);

                std::vector<std::vector<p2t::Point>> holeStorages;
                holeStorages.reserve(child->Count());
                for (auto& holeChild : *child)
                {
                    auto& holePoly = holeChild->Polygon();
                    if (holePoly.size() < 3)
                        continue;
                    auto& hs = holeStorages.emplace_back();
                    hs.reserve(holePoly.size());
                    std::vector<p2t::Point*> holePts;
                    holePts.reserve(holePoly.size());
                    for (auto& p : holePoly)
                        holePts.push_back(&hs.emplace_back(static_cast<double>(p.x) / kClipperScale,
                                                            static_cast<double>(p.y) / kClipperScale));
                    cdt.AddHole(holePts);
                }

                cdt.Triangulate();

                std::unordered_map<const p2t::Point*, uint32_t> indexOf;
                indexOf.reserve(outerStorage.size() + holeStorages.size() * 4);
                for (auto& p : outerStorage)
                    indexOf.emplace(&p, addVertex(Vec2(static_cast<float>(p.x), static_cast<float>(p.y)),
                                                   Vec2::zero, color));
                for (auto& hs : holeStorages)
                    for (auto& p : hs)
                        indexOf.emplace(&p, addVertex(Vec2(static_cast<float>(p.x), static_cast<float>(p.y)),
                                                       Vec2::zero, color));

                for (auto* tri : cdt.GetTriangles())
                    addTriangle(indexOf.at(tri->GetPoint(0)), indexOf.at(tri->GetPoint(1)),
                                indexOf.at(tri->GetPoint(2)));

                for (auto& holeChild : *child)
                    if (holeChild->Count() > 0)
                        triangulateChildren(*holeChild);
            }
        };
    triangulateChildren(solution);
}

// Fills a polygon. Convex input (the common case: rects, triangles, circles, most user
// shapes) is fanned directly with N unique vertices instead of (N-2) fully duplicated
// triangles. Concave input still goes through poly2tri, but triangles are mapped back to
// shared vertex indices via pointer arithmetic into the (contiguous) input point storage,
// instead of re-adding a fresh vertex per triangle corner.
void DrawNodeEx::buildFillPoly(std::span<const Vec2> pointsIn, const Color& color)
{
    if (color.a <= 0.0f)
        return;

    size_t count = pointsIn.size();
    if (count >= 3 && pointsIn[0] == pointsIn[count - 1])
        --count;
    if (count < 3)
        return;

    std::span<const Vec2> pts = pointsIn.subspan(0, count);

    if (isConvexSpan(pts))
    {
        uint32_t base = static_cast<uint32_t>(_vertices.size());
        _vertices.reserve(_vertices.size() + count);
        for (auto& p : pts)
            addVertex(p, Vec2::zero, color);

        _indices.reserve(_indices.size() + (count - 2) * 3);
        for (size_t i = 1; i + 1 < count; ++i)
            addTriangle(base, base + static_cast<uint32_t>(i), base + static_cast<uint32_t>(i + 1));
        return;
    }

    // Self-union through Clipper2 first: poly2tri requires a SIMPLE polygon, and would
    // produce garbage (or crash) on input whose edges cross or overlap - e.g. a hand-built
    // or procedurally offset polygon with overlapping segments. Unioning the polygon against
    // itself (NonZero fill) resolves any overlap/self-intersection into one or more simple
    // polygons; an already-simple polygon comes back unchanged (at the cost of the union
    // pass itself, which is cheap relative to triangulation).
    Clipper2Lib::Paths64 solution;
    {
        Clipper2Lib::Clipper64 clipper;
        clipper.AddSubject({toClipperPath(pts)});
        clipper.Execute(Clipper2Lib::ClipType::Union, Clipper2Lib::FillRule::NonZero, solution);
    }

    for (auto& simplePath : solution)
    {
        if (simplePath.size() < 3)
            continue;

        std::vector<p2t::Point> storage;
        storage.reserve(simplePath.size());
        std::vector<p2t::Point*> poly;
        poly.reserve(simplePath.size());
        for (auto& p : simplePath)
            poly.push_back(&storage.emplace_back(static_cast<double>(p.x) / kClipperScale,
                                                  static_cast<double>(p.y) / kClipperScale));

        p2t::CDT cdt(poly);
        cdt.Triangulate();

        uint32_t base = static_cast<uint32_t>(_vertices.size());
        _vertices.reserve(_vertices.size() + storage.size());
        for (auto& p : storage)
            addVertex(Vec2(static_cast<float>(p.x), static_cast<float>(p.y)), Vec2::zero, color);

        auto triangles = cdt.GetTriangles();
        _indices.reserve(_indices.size() + triangles.size() * 3);
        for (auto* tri : triangles)
        {
            uint32_t idx[3];
            for (int k = 0; k < 3; ++k)
                idx[k] = base + static_cast<uint32_t>(tri->GetPoint(k) - storage.data());
            addTriangle(idx[0], idx[1], idx[2]);
        }
    }
}

std::span<const Vec2> DrawNodeEx::unitCircleLUT(unsigned int segments)
{
    // Shared across every DrawNodeEx instance, keyed by segment count, instead of each
    // DrawNode instance owning its own manually new[]/delete[]-managed copy. Axmol's
    // rendering/scene-graph code (DrawNode's own per-instance cache included) is only ever
    // touched from the render thread, so this static cache needs no synchronization either.
    static std::unordered_map<unsigned int, tlx::pod_vector<Vec2>> cache;

    auto it = cache.find(segments);
    if (it != cache.end())
        return std::span<const Vec2>(it->second.data(), it->second.size());

    tlx::pod_vector<Vec2> lut(segments);
    const float coef = 2.0f * static_cast<float>(M_PI) / static_cast<float>(segments);
    for (unsigned int i = 0; i < segments; ++i)
    {
        const float rad = i * coef;
        lut[i]           = Vec2(cosf(rad), sinf(rad));
    }

    auto inserted = cache.emplace(segments, std::move(lut)).first;
    return std::span<const Vec2>(inserted->second.data(), inserted->second.size());
}

void DrawNodeEx::appendCircleRing(const Vec2& center, float radius, unsigned int segments, tlx::pod_vector<Vec2>& out) const
{
    auto lut = unitCircleLUT(segments);
    out.resize(lut.size());
    for (size_t i = 0; i < lut.size(); ++i)
        out[i] = center + lut[i] * radius;
}

void DrawNodeEx::drawLine(const Vec2& from, const Vec2& to, const Color& color, float thickness, EndStyle capStart, EndStyle capEnd)
{
    buildThickLine(applyLocalTransform(from), applyLocalTransform(to), color, thickness, capStart, capEnd);
}

void DrawNodeEx::drawTriangle(const Vec2& p1, const Vec2& p2, const Vec2& p3, const Color& color, float thickness)
{
    Vec2 pts[3] = {applyLocalTransform(p1), applyLocalTransform(p2), applyLocalTransform(p3)};
    buildStrokeRing(pts, color, thickness);
}

void DrawNodeEx::drawTriangle(const Vec2* vertices3, const Color& color, float thickness)
{
    drawTriangle(vertices3[0], vertices3[1], vertices3[2], color, thickness);
}

void DrawNodeEx::drawSolidTriangle(const Vec2& p1,
                                   const Vec2& p2,
                                   const Vec2& p3,
                                   const Color& fillColor,
                                   const Color& borderColor,
                                   float thickness)
{
    Vec2 pts[3] = {applyLocalTransform(p1), applyLocalTransform(p2), applyLocalTransform(p3)};
    buildFillPoly(pts, fillColor);
    if (thickness > 0.0f)
        buildStrokeRing(pts, borderColor, thickness);
}

void DrawNodeEx::drawSolidTriangle(const Vec2* vertices3, const Color& fillColor, const Color& borderColor,
                                   float thickness)
{
    drawSolidTriangle(vertices3[0], vertices3[1], vertices3[2], fillColor, borderColor, thickness);
}

void DrawNodeEx::drawRect(const Vec2& origin, const Vec2& destination, const Color& color, float thickness)
{
    Vec2 pts[4] = {origin, Vec2(destination.x, origin.y), destination, Vec2(origin.x, destination.y)};
    for (auto& p : pts)
        p = applyLocalTransform(p);
    buildStrokeRing(pts, color, thickness);
}

void DrawNodeEx::drawSolidRect(const Vec2& origin,
                               const Vec2& destination,
                               const Color& fillColor,
                               float thickness,
                               const Color& borderColor)
{
    Vec2 pts[4] = {origin, Vec2(destination.x, origin.y), destination, Vec2(origin.x, destination.y)};
    for (auto& p : pts)
        p = applyLocalTransform(p);
    buildFillPoly(pts, fillColor);
    if (thickness > 0.0f)
        buildStrokeRing(pts, borderColor, thickness);
}

void DrawNodeEx::drawPoly(std::span<const Vec2> points, bool closed, const Color& color, float thickness)
{
    if (points.size() < 2)
        return;

    points = applyLocalTransform(points);

    if (closed)
    {
        buildStrokeRing(points, color, thickness);
        return;
    }

    for (size_t i = 0; i + 1 < points.size(); ++i)
        buildThickLine(points[i], points[i + 1], color, thickness, EndStyle::Round, EndStyle::Round);
}

void DrawNodeEx::drawSolidPoly(std::span<const Vec2> points, const Color& fillColor, float thickness, const Color& borderColor)
{
    points = applyLocalTransform(points);
    buildFillPoly(points, fillColor);
    if (thickness > 0.0f)
        buildStrokeRing(points, borderColor, thickness);
}

void DrawNodeEx::drawPoly(const Vec2* points, unsigned int numberOfPoints, bool closed, const Color& color,
                          float thickness, bool /*isconvex*/)
{
    drawPoly(std::span<const Vec2>(points, numberOfPoints), closed, color, thickness);
}

void DrawNodeEx::drawSolidPoly(const Vec2* points, unsigned int numberOfPoints, const Color& fillColor,
                               float thickness, const Color& borderColor, bool /*isconvex*/)
{
    drawSolidPoly(std::span<const Vec2>(points, numberOfPoints), fillColor, thickness, borderColor);
}

void DrawNodeEx::drawCircle(const Vec2& center, float radius, const Color& color, float thickness, unsigned int segments)
{
    if (segments == 0)
        segments = AX_DRAWNODE_PRE_CALCULATING_VERTICES;

    appendCircleRing(center, radius, segments, _pointScratch);
    auto ring = applyLocalTransform(std::span<const Vec2>(_pointScratch.data(), _pointScratch.size()));
    buildStrokeRing(ring, color, thickness);
}

void DrawNodeEx::drawSolidCircle(const Vec2& center,
                                 float radius,
                                 const Color& fillColor,
                                 float thickness,
                                 const Color& borderColor,
                                 unsigned int segments)
{
    if (segments == 0)
        segments = AX_DRAWNODE_PRE_CALCULATING_VERTICES;

    appendCircleRing(center, radius, segments, _pointScratch);
    auto ring = applyLocalTransform(std::span<const Vec2>(_pointScratch.data(), _pointScratch.size()));
    buildFillPoly(ring, fillColor);
    if (thickness > 0.0f)
        buildStrokeRing(ring, borderColor, thickness);
}

void DrawNodeEx::drawCircle(const Vec2& center,
                            float radius,
                            float angle,
                            unsigned int segments,
                            bool drawLineToCenter,
                            float scaleX,
                            float scaleY,
                            const Color& color,
                            float thickness)
{
    if (segments == 0)
        segments = AX_DRAWNODE_PRE_CALCULATING_VERTICES;

    std::vector<Vec2> ring;
    appendEllipseRing(center, radius, angle, segments, scaleX, scaleY, ring);
    drawPoly(ring, true, color, thickness);
    if (drawLineToCenter)
        drawLine(center, ring[0], color, thickness);
}

void DrawNodeEx::drawCircle(const Vec2& center,
                            float radius,
                            float angle,
                            unsigned int segments,
                            bool drawLineToCenter,
                            const Color& color,
                            float thickness)
{
    drawCircle(center, radius, angle, segments, drawLineToCenter, 1.0f, 1.0f, color, thickness);
}

void DrawNodeEx::drawSolidCircle(const Vec2& center,
                                 float radius,
                                 float angle,
                                 unsigned int segments,
                                 float scaleX,
                                 float scaleY,
                                 const Color& fillColor,
                                 float thickness,
                                 const Color& borderColor,
                                 bool drawLineToCenter)
{
    if (segments == 0)
        segments = AX_DRAWNODE_PRE_CALCULATING_VERTICES;

    std::vector<Vec2> ring;
    appendEllipseRing(center, radius, angle, segments, scaleX, scaleY, ring);
    drawSolidPoly(ring, fillColor, thickness, borderColor);
    if (drawLineToCenter)
        drawLine(center, ring[0], borderColor, thickness);
}

void DrawNodeEx::drawSolidCircle(const Vec2& center,
                                 float radius,
                                 float angle,
                                 unsigned int segments,
                                 float scaleX,
                                 float scaleY,
                                 const Color& color)
{
    drawSolidCircle(center, radius, angle, segments, scaleX, scaleY, color, 0.0f, Color(0, 0, 0, 0), false);
}

void DrawNodeEx::drawSolidCircle(const Vec2& center, float radius, float angle, unsigned int segments, const Color& color)
{
    drawSolidCircle(center, radius, angle, segments, 1.0f, 1.0f, color, 0.0f, Color(0, 0, 0, 0), false);
}

void DrawNodeEx::drawRect(const Vec2& p1, const Vec2& p2, const Vec2& p3, const Vec2& p4, const Color& color,
                          float thickness)
{
    Vec2 pts[4] = {p1, p2, p3, p4};
    for (auto& p : pts)
        p = applyLocalTransform(p);
    buildStrokeRing(pts, color, thickness);
}

void DrawNodeEx::drawDot(const Vec2& pos, float radius, const Color& color)
{
    drawSolidCircle(pos, radius, color);
}

void DrawNodeEx::drawSegment(const Vec2& from, const Vec2& to, float thickness, const Color& color, EndStyle capStart,
                             EndStyle capEnd)
{
    drawLine(from, to, color, thickness, capStart, capEnd);
}

void DrawNodeEx::drawColoredTriangle(const Vec2& p1, const Vec2& p2, const Vec2& p3, const Color& c1, const Color& c2,
                                     const Color& c3)
{
    uint32_t i0 = addVertex(applyLocalTransform(p1), Vec2::zero, c1);
    uint32_t i1 = addVertex(applyLocalTransform(p2), Vec2::zero, c2);
    uint32_t i2 = addVertex(applyLocalTransform(p3), Vec2::zero, c3);
    addTriangle(i0, i1, i2);
}

void DrawNodeEx::drawColoredTriangle(const Vec2* vertices3, const Color* color3)
{
    drawColoredTriangle(vertices3[0], vertices3[1], vertices3[2], color3[0], color3[1], color3[2]);
}

void DrawNodeEx::drawStar(const Vec2& center, float radiusI, float radiusO, unsigned int segments, const Color& color,
                          float thickness)
{
    if (segments == 0)
        return;
    std::vector<Vec2> pts;
    appendStarRing(center, radiusI, radiusO, segments, pts);
    drawPoly(pts, true, color, thickness);
}

void DrawNodeEx::drawSolidStar(const Vec2& center, float radiusI, float radiusO, unsigned int segments,
                               const Color& color, const Color& filledColor, float thickness)
{
    if (segments == 0)
        return;
    std::vector<Vec2> pts;
    appendStarRing(center, radiusI, radiusO, segments, pts);
    drawSolidPoly(pts, filledColor, thickness, color);
}

void DrawNodeEx::drawPolygon(std::span<const Vec2> verts, const Color& fillColor, float thickness,
                             const Color& borderColor)
{
    drawSolidPoly(verts, fillColor, thickness, borderColor);
}

void DrawNodeEx::drawSolidPolygon(std::span<const Vec2> verts, const Color& fillColor, float thickness,
                                  const Color& borderColor)
{
    drawSolidPoly(verts, fillColor, thickness, borderColor);
}

void DrawNodeEx::drawPolygon(const Vec2* verts, int count, const Color& fillColor, float thickness,
                             const Color& borderColor, bool /*isconvex*/)
{
    drawSolidPoly(std::span<const Vec2>(verts, static_cast<size_t>(count)), fillColor, thickness, borderColor);
}

void DrawNodeEx::drawPolygon(const Vec2* verts, int count, float thickness, const Color& borderColor,
                             bool /*isconvex*/)
{
    drawPoly(std::span<const Vec2>(verts, static_cast<size_t>(count)), true, borderColor, thickness);
}

void DrawNodeEx::drawSolidPolygon(const Vec2* verts, int count, const Color& fillColor, float thickness,
                                  const Color& borderColor, bool /*isconvex*/)
{
    drawSolidPoly(std::span<const Vec2>(verts, static_cast<size_t>(count)), fillColor, thickness, borderColor);
}

void DrawNodeEx::buildRoundedRectPoints(const Vec2& origin, const Vec2& destination, float crLB, float crLT,
                                         float crRT, float crRB, CornerMode mode, tlx::pod_vector<Vec2>& out)
{
    out.clear();

    const unsigned int segments = (mode == CornerMode::Round) ? 12u : 1u;
    const float step            = AX_DEGREES_TO_RADIANS(-90.0f) / static_cast<float>(segments);

    auto appendCorner = [&](const Vec2& center, float radius, float startDeg) {
        const float startRad = AX_DEGREES_TO_RADIANS(startDeg);
        for (unsigned int i = 0; i <= segments; ++i)
        {
            const float rad = startRad + step * static_cast<float>(i);
            out.push_back(Vec2(center.x + radius * cosf(rad), center.y + radius * sinf(rad)));
        }
    };

    appendCorner(Vec2(origin.x + crLB, origin.y + crLB), crLB, 270.0f);
    appendCorner(Vec2(origin.x + crLT, destination.y - crLT), crLT, 180.0f);
    appendCorner(Vec2(destination.x - crRT, destination.y - crRT), crRT, 90.0f);
    appendCorner(Vec2(destination.x - crRB, origin.y + crRB), crRB, 0.0f);
}

void DrawNodeEx::drawCornerRect(const Vec2& origin, const Vec2& destination, const Color& color, float thickness,
                                float crLB, float crLT, float crRT, float crRB, CornerMode mode)
{
    tlx::pod_vector<Vec2> pts;
    buildRoundedRectPoints(origin, destination, crLB, crLT, crRT, crRB, mode, pts);
    drawPoly(std::span<const Vec2>(pts.data(), pts.size()), true, color, thickness);
}

void DrawNodeEx::drawSolidCornerRect(const Vec2& origin, const Vec2& destination, const Color& fillColor,
                                     const Color& borderColor, float thickness, float crLB, float crLT, float crRT,
                                     float crRB, CornerMode mode)
{
    tlx::pod_vector<Vec2> pts;
    buildRoundedRectPoints(origin, destination, crLB, crLT, crRT, crRB, mode, pts);
    drawSolidPoly(std::span<const Vec2>(pts.data(), pts.size()), fillColor, thickness, borderColor);
}

void DrawNodeEx::drawPie(const Vec2& center,
                         float radius,
                         float rotation,
                         int startAngle,
                         int endAngle,
                         float scaleX,
                         float scaleY,
                         const Color& fillColor,
                         const Color& borderColor,
                         DrawMode drawMode,
                         float thickness)
{
    if (startAngle == endAngle)
        return;

    if (std::abs(endAngle - startAngle) >= 360)
    {
        // A full sweep: draw it as a circle/ellipse instead.
        switch (drawMode)
        {
        case DrawMode::Fill:
        case DrawMode::FillWithLine:
        case DrawMode::Semi:
            drawSolidCircle(center, radius, 0.0f, 360, scaleX, scaleY, fillColor, thickness, borderColor);
            break;
        case DrawMode::Outline:
        case DrawMode::Line:
            drawCircle(center, radius, 0.0f, 360, false, scaleX, scaleY, borderColor, thickness);
            break;
        }
        return;
    }

    if (startAngle > endAngle)
        std::swap(startAngle, endAngle);

    const float angleRad = AX_DEGREES_TO_RADIANS(rotation);
    std::vector<Vec2> arc;
    arc.reserve(static_cast<size_t>(endAngle - startAngle) + 1);
    for (int i = startAngle; i <= endAngle; ++i)
    {
        const float rad = AX_DEGREES_TO_RADIANS(static_cast<float>(i)) + angleRad;
        arc.emplace_back(center.x + radius * cosf(rad) * scaleX, center.y + radius * sinf(rad) * scaleY);
    }

    switch (drawMode)
    {
    case DrawMode::Fill:
    {
        std::vector<Vec2> wedge = arc;
        wedge.push_back(center);
        drawSolidPoly(wedge, fillColor, 0.0f, Color(0, 0, 0, 0));
        wedge.push_back(arc[0]);
        drawPoly(wedge, false, borderColor, thickness);
        break;
    }
    case DrawMode::FillWithLine:
    {
        std::vector<Vec2> wedge = arc;
        wedge.push_back(center);
        drawSolidPoly(wedge, fillColor, 0.0f, Color(0, 0, 0, 0));
        drawPoly(arc, false, borderColor, thickness);
        break;
    }
    case DrawMode::Outline:
    {
        std::vector<Vec2> wedge = arc;
        wedge.push_back(center);
        wedge.push_back(arc[0]);
        drawPoly(wedge, false, borderColor, thickness);
        break;
    }
    case DrawMode::Line:
        drawPoly(arc, false, borderColor, thickness);
        break;
    case DrawMode::Semi:
        if (fillColor.a > 0.0f)
            drawSolidPoly(arc, fillColor, 0.0f, borderColor);
        drawPoly(arc, true, borderColor, thickness);
        break;
    }
}

void DrawNodeEx::drawPie(const Vec2& center,
                         float radius,
                         float rotation,
                         int startAngle,
                         int endAngle,
                         float scaleX,
                         float scaleY,
                         const Color& color,
                         DrawMode drawMode)
{
    drawPie(center, radius, rotation, startAngle, endAngle, scaleX, scaleY, Color(0, 0, 0, 0), color, drawMode, 1.0f);
}

void DrawNodeEx::drawCardinalSpline(std::span<const Vec2> controlPoints, float tension, unsigned int segments,
                                    const Color& color, float thickness, bool closed)
{
    if (controlPoints.size() < 2 || segments == 0)
        return;

    std::vector<Vec2> config;
    const bool loop = closed && controlPoints.size() > 2;
    if (loop)
    {
        const size_t n = controlPoints.size();
        config.reserve(n + 4);
        config.push_back(controlPoints[n - 2]);
        config.push_back(controlPoints[n - 1]);
        config.insert(config.end(), controlPoints.begin(), controlPoints.end());
        config.push_back(controlPoints[0]);
        config.push_back(controlPoints[1]);
    }
    else
    {
        config.assign(controlPoints.begin(), controlPoints.end());
    }

    auto at = [&config](ptrdiff_t idx) -> const Vec2& {
        idx = std::clamp<ptrdiff_t>(idx, 0, static_cast<ptrdiff_t>(config.size()) - 1);
        return config[idx];
    };

    const float deltaT = 1.0f / static_cast<float>(config.size());
    std::vector<Vec2> vertices;
    vertices.reserve(segments);

    unsigned int segCount = segments;
    for (unsigned int i = 0; i < segCount; ++i)
    {
        const float dt     = static_cast<float>(i) / static_cast<float>(segCount);
        const ptrdiff_t p = static_cast<ptrdiff_t>(dt / deltaT);

        if (p >= static_cast<ptrdiff_t>(config.size()) - 1)
        {
            vertices.push_back(config.back());
            segCount = i + 1;
            break;
        }

        const float lt = (dt - deltaT * static_cast<float>(p)) / deltaT;
        vertices.push_back(cardinalSplineAt(at(p - 1), at(p), at(p + 1), at(p + 2), tension, lt));
    }

    if (loop)
    {
        const unsigned int seg = segCount / static_cast<unsigned int>(config.size() - 2);
        if (seg > 0 && segCount > seg * 2)
        {
            for (unsigned int i = seg; i < segCount - seg; ++i)
                vertices[i - seg] = vertices[i];
            segCount -= seg * 2;
            vertices.resize(segCount);
        }
    }

    drawPoly(vertices, false, color, thickness);
}

void DrawNodeEx::drawCatmullRom(std::span<const Vec2> points, unsigned int segments, const Color& color,
                                float thickness, bool closed)
{
    drawCardinalSpline(points, 0.5f, segments, color, thickness, closed);
}

void DrawNodeEx::setVertices(std::span<const V2F_T2F_C4F> vertices)
{
    _vertices.assign(vertices.data(), vertices.data() + vertices.size());
    _geometryDirty = true;
}

void DrawNodeEx::drawPoint(const Vec2& point, float pointSize)
{
    drawPoint(point, pointSize, _currentFillColor);
}

void DrawNodeEx::drawPoints(std::span<const Vec2> points, float pointSize)
{
    drawPoints(points, pointSize, _currentFillColor);
}

void DrawNodeEx::drawLine(const Vec2& from, const Vec2& to)
{
    drawLine(from, to, _currentFillColor, _currentThickness, _currentCapStart, _currentCapEnd);
}

void DrawNodeEx::drawTriangle(const Vec2& p1, const Vec2& p2, const Vec2& p3)
{
    drawTriangle(p1, p2, p3, _currentFillColor, _currentThickness);
}

void DrawNodeEx::drawSolidTriangle(const Vec2& p1, const Vec2& p2, const Vec2& p3)
{
    drawSolidTriangle(p1, p2, p3, _currentFillColor, _currentBorderColor, _currentThickness);
}

void DrawNodeEx::drawRect(const Vec2& origin, const Vec2& destination)
{
    drawRect(origin, destination, _currentFillColor, _currentThickness);
}

void DrawNodeEx::drawSolidRect(const Vec2& origin, const Vec2& destination)
{
    drawSolidRect(origin, destination, _currentFillColor, _currentThickness, _currentBorderColor);
}

void DrawNodeEx::drawPoly(std::span<const Vec2> points, bool closed)
{
    if (!closed && points.size() >= 2)
    {
        if (_currentCapStart == _currentCapEnd)
        {
            // Single Clipper2 offset pass over the WHOLE polyline: this is what merges
            // overlapping/self-intersecting segments (a path that doubles back or crosses
            // itself) into one clean outline. Clipper2's offset only takes one end-type per
            // call, so this fast path needs both ends to share a cap style.
            buildOffsetStroke(points, _currentFillColor, _currentThickness, /*closed*/ false, _currentCapStart);
            return;
        }

        // Mixed start/end caps: Clipper2 can't express that in a single offset call, so fall
        // back to one buildThickLine() per segment (each segment's own overlap, if any, isn't
        // merged - only buildOffsetStroke's single-pass path offers that).
        for (size_t i = 0; i + 1 < points.size(); ++i)
        {
            const EndStyle capStart = (i == 0) ? _currentCapStart : EndStyle::Round;
            const EndStyle capEnd   = (i + 2 == points.size()) ? _currentCapEnd : EndStyle::Round;
            buildThickLine(points[i], points[i + 1], _currentFillColor, _currentThickness, capStart, capEnd);
        }
        return;
    }

    drawPoly(points, closed, _currentFillColor, _currentThickness);
}

void DrawNodeEx::drawSolidPoly(std::span<const Vec2> points)
{
    drawSolidPoly(points, _currentFillColor, _currentThickness, _currentBorderColor);
}

void DrawNodeEx::drawCircle(const Vec2& center, float radius, unsigned int segments)
{
    drawCircle(center, radius, _currentFillColor, _currentThickness, segments);
}

void DrawNodeEx::drawSolidCircle(const Vec2& center, float radius, unsigned int segments)
{
    drawSolidCircle(center, radius, _currentFillColor, _currentThickness, _currentBorderColor, segments);
}

}  // namespace ax
