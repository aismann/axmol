/****************************************************************************
 Copyright (c) 2019-present Simdsoft Limited.

 https://axmol.dev/

 SPDX-License-Identifier: MIT
 ****************************************************************************/

/*
 * DrawNodeEx - a faster, modernized sibling of ax::DrawNode.
 *
 * Compared to DrawNode, this implementation:
 *  - Builds ONE shared, indexed vertex/index buffer for all fill + stroke geometry
 *    instead of a fully non-indexed triangle soup. Shared vertices (fan centers,
 *    polygon edges, stroke rings) are stored once and referenced by index, which
 *    cuts the vertex payload uploaded to the GPU roughly 2-3x for typical shapes.
 *  - Never heap-allocates on the per-primitive hot path: a reusable scratch buffer
 *    replaces DrawNode::_transform()'s "return a freshly allocated vector by value
 *    on every call" pattern.
 *  - Shares a single immutable unit-circle lookup table across all instances
 *    (keyed by segment count) instead of every DrawNode owning its own manually
 *    new[]/delete[]-managed copy.
 *  - Uses a single, correct miter-based stroke algorithm (with a miter-limit
 *    clamp to avoid spikes on sharp corners) for every thickness value, instead
 *    of DrawNode's two different code paths chosen by an exact `thickness == 1.0f`
 *    comparison.
 *  - Takes std::span<const Vec2> instead of (const Vec2*, count) pairs.
 *  - Concave fills tolerate self-intersecting/overlapping edges: the polygon is first
 *    self-unioned with Clipper2 (which also resolves it into one or more simple polygons),
 *    then each simple result is triangulated. DrawNode's fill path assumes a simple
 *    polygon and produces garbage (or crashes poly2tri) on overlapping input.
 *
 * Scope: in addition to DrawNode's core primitives (points, lines, triangles, rects,
 * polygons, circles), this also covers drawDot, drawSegment, drawColoredTriangle,
 * drawStar/drawSolidStar, drawPolygon/drawSolidPolygon, drawCornerRect/
 * drawSolidCornerRect, drawPie, drawCardinalSpline/drawCatmullRom (span-based instead
 * of PointArray-based) and the "advanced settings" local transform. Not ported: the
 * PointStyle (Circle/Rect) point-rendering variants, and DrawNode's niche
 * drawSolidCircle(center, radius, fillColor, lineColor, angle-or-vec) decorative
 * "circle with a radius line" overload.
 */

#pragma once

#include <span>
#include "axmol/scene/Node.h"
#include "axmol/base/Types.h"
#include "axmol/math/Math.h"
#include "axmol/math/Vertex.h"
#include "axmol/tlx/vector.hpp"
#include "axmol/renderer/CustomCommand.h"

namespace ax
{

/**
 * @addtogroup _2d
 * @{
 */

/** @class DrawNodeEx
 * @brief Faster, modernized sibling of DrawNode. @see DrawNode for the original.
 */
class AX_DLL DrawNodeEx : public Node, public BlendProtocol
{
public:
    enum class EndStyle
    {
        Square,
        Round,
        Butt
    };

    /// Corner style for drawCornerRect()/drawSolidCornerRect().
    enum class CornerMode
    {
        Round,
        Bevel
    };

    /// Pie slice rendering mode for drawPie(). @see DrawNode::DrawMode.
    enum class DrawMode
    {
        Fill,
        Outline,
        Line,
        Semi,
        FillWithLine,
    };

    static DrawNodeEx* create();

    /// Draw a single point.
    void drawPoint(const Vec2& point, float pointSize, const Color& color);
    /// Draw many points sharing one size/color.
    void drawPoints(std::span<const Vec2> points, float pointSize, const Color& color);
    /// Legacy pointer+count form of drawPoints().
    void drawPoints(const Vec2* position, unsigned int numberOfPoints, float pointSize, const Color& color);
    /// Legacy pointer+count form of drawPoints(), with a fixed pointSize of 1.0.
    void drawPoints(const Vec2* position, unsigned int numberOfPoints, const Color& color);

    /// Draw a quadratic Bezier curve (a stroke only, never filled).
    void drawQuadBezier(const Vec2& origin, const Vec2& control, const Vec2& destination, unsigned int segments,
                        const Color& color, float thickness = 1.0f);
    /// Draw a cubic Bezier curve (a stroke only, never filled).
    void drawCubicBezier(const Vec2& origin, const Vec2& control1, const Vec2& control2, const Vec2& destination,
                         unsigned int segments, const Color& color, float thickness = 1.0f);

    /// Draw a thick line with optional rounded/square/butt end caps.
    void drawLine(const Vec2& from,
                  const Vec2& to,
                  const Color& color,
                  float thickness   = 1.0f,
                  EndStyle capStart = EndStyle::Round,
                  EndStyle capEnd   = EndStyle::Round);

    /// Draw a triangle outline.
    void drawTriangle(const Vec2& p1, const Vec2& p2, const Vec2& p3, const Color& color, float thickness = 1.0f);
    /// Legacy array form of drawTriangle(): vertices3[0..2].
    void drawTriangle(const Vec2* vertices3, const Color& color, float thickness = 1.0f);
    /// Draw a filled (optionally bordered) triangle.
    void drawSolidTriangle(const Vec2& p1,
                           const Vec2& p2,
                           const Vec2& p3,
                           const Color& fillColor,
                           const Color& borderColor = Color(0, 0, 0, 0),
                           float thickness          = 1.0f);
    /// Legacy array form of drawSolidTriangle(): vertices3[0..2].
    void drawSolidTriangle(const Vec2* vertices3,
                           const Color& fillColor,
                           const Color& borderColor,
                           float thickness = 1.0f);

    /// Draw a rectangle outline.
    void drawRect(const Vec2& origin, const Vec2& destination, const Color& color, float thickness = 1.0f);
    /// Draw a filled (optionally bordered) rectangle.
    void drawSolidRect(const Vec2& origin,
                       const Vec2& destination,
                       const Color& fillColor,
                       float thickness          = 0.0f,
                       const Color& borderColor = Color(0, 0, 0, 0));

    /// Draw a polygon/polyline outline. `closed` connects the last point back to the first.
    void drawPoly(std::span<const Vec2> points, bool closed, const Color& color, float thickness = 1.0f);
    /// Legacy pointer+count form of drawPoly(). `isconvex` is accepted for source compatibility
    /// and ignored: convexity is detected automatically.
    void drawPoly(const Vec2* points,
                 unsigned int numberOfPoints,
                 bool closed,
                 const Color& color,
                 float thickness = 1.0f,
                 bool isconvex   = false);
    /// Draw a filled (optionally bordered) polygon. Handles both convex and concave input.
    void drawSolidPoly(std::span<const Vec2> points,
                       const Color& fillColor,
                       float thickness          = 0.0f,
                       const Color& borderColor = Color(0, 0, 0, 0));
    /// Legacy pointer+count form of drawSolidPoly(). `isconvex` is accepted for source
    /// compatibility and ignored: convexity is detected automatically.
    void drawSolidPoly(const Vec2* points,
                       unsigned int numberOfPoints,
                       const Color& fillColor,
                       float thickness          = 0.0f,
                       const Color& borderColor = Color(0, 0, 0, 0),
                       bool isconvex            = false);

    /// Draw a circle outline. `segments` of 0 picks a sensible default.
    void drawCircle(const Vec2& center,
                    float radius,
                    const Color& color,
                    float thickness      = 1.0f,
                    unsigned int segments = 0);
    /// Draw a filled (optionally bordered) circle.
    void drawSolidCircle(const Vec2& center,
                        float radius,
                        const Color& fillColor,
                        float thickness          = 0.0f,
                        const Color& borderColor = Color(0, 0, 0, 0),
                        unsigned int segments     = 0);

    /// Draw a circle outline, with an angle offset, explicit segment count, an optional
    /// line to the center, and independent x/y radius scale (an ellipse when they differ).
    void drawCircle(const Vec2& center,
                    float radius,
                    float angle,
                    unsigned int segments,
                    bool drawLineToCenter,
                    float scaleX,
                    float scaleY,
                    const Color& color,
                    float thickness = 1.0f);
    /// Same, with scaleX = scaleY = 1.
    void drawCircle(const Vec2& center,
                    float radius,
                    float angle,
                    unsigned int segments,
                    bool drawLineToCenter,
                    const Color& color,
                    float thickness = 1.0f);

    /// Draw a filled (optionally bordered) circle, with an angle offset, explicit segment
    /// count, and independent x/y radius scale (an ellipse when they differ).
    void drawSolidCircle(const Vec2& center,
                        float radius,
                        float angle,
                        unsigned int segments,
                        float scaleX,
                        float scaleY,
                        const Color& fillColor,
                        float thickness,
                        const Color& borderColor,
                        bool drawLineToCenter = false);
    /// Same, filled only (no border).
    void drawSolidCircle(const Vec2& center,
                        float radius,
                        float angle,
                        unsigned int segments,
                        float scaleX,
                        float scaleY,
                        const Color& color);
    /// Same, with scaleX = scaleY = 1, filled only (no border).
    void drawSolidCircle(const Vec2& center, float radius, float angle, unsigned int segments, const Color& color);

    /// Draw a rectangle outline given 4 explicit corner points (not necessarily axis-aligned).
    void drawRect(const Vec2& p1, const Vec2& p2, const Vec2& p3, const Vec2& p4, const Color& color,
                  float thickness = 1.0f);

    /// Draw a filled dot (a borderless solid circle). @see drawSolidCircle.
    void drawDot(const Vec2& pos, float radius, const Color& color);

    /// Legacy alias for drawLine(), with `thickness` ordered before `color` to match
    /// DrawNode::drawSegment()'s historical parameter order.
    void drawSegment(const Vec2& from,
                     const Vec2& to,
                     float thickness,
                     const Color& color,
                     EndStyle capStart = EndStyle::Round,
                     EndStyle capEnd   = EndStyle::Round);

    /// Draw a single filled triangle with an independent color per vertex (a color
    /// gradient across the triangle). Unlike drawTriangle()/drawSolidTriangle(), this has
    /// no single fill/border color and no stroke.
    void drawColoredTriangle(const Vec2& p1, const Vec2& p2, const Vec2& p3, const Color& c1, const Color& c2,
                              const Color& c3);
    /// Legacy array form of drawColoredTriangle(): vertices3[0..2] and color3[0..2].
    void drawColoredTriangle(const Vec2* vertices3, const Color* color3);

    /// Draw a star outline (alternating inner/outer radius points).
    void drawStar(const Vec2& center, float radiusI, float radiusO, unsigned int segments, const Color& color,
                  float thickness = 1.0f);
    /// Draw a filled star with a (possibly differently-colored) outline.
    void drawSolidStar(const Vec2& center, float radiusI, float radiusO, unsigned int segments, const Color& color,
                       const Color& filledColor, float thickness = 1.0f);

    /// Legacy alias for drawSolidPoly(), matching DrawNode::drawPolygon()'s parameter order.
    void drawPolygon(std::span<const Vec2> verts, const Color& fillColor, float thickness, const Color& borderColor);
    /// Legacy pointer+count form of drawPolygon(). `isconvex` is accepted for source
    /// compatibility and ignored: convexity is detected automatically.
    void drawPolygon(const Vec2* verts,
                     int count,
                     const Color& fillColor,
                     float thickness,
                     const Color& borderColor,
                     bool isconvex = false);
    /// Outline-only legacy form of drawPolygon() (no fill).
    void drawPolygon(const Vec2* verts, int count, float thickness, const Color& borderColor,
                     bool isconvex = false);
    /// Legacy alias for drawSolidPoly(). @see drawPolygon().
    void drawSolidPolygon(std::span<const Vec2> verts, const Color& fillColor, float thickness,
                          const Color& borderColor);
    /// Legacy pointer+count form of drawSolidPolygon(). `isconvex` is accepted for source
    /// compatibility and ignored: convexity is detected automatically.
    void drawSolidPolygon(const Vec2* verts,
                          int count,
                          const Color& fillColor,
                          float thickness,
                          const Color& borderColor,
                          bool isconvex = false);

    /// Draw a rectangle outline with independently rounded (or beveled) corners.
    void drawCornerRect(const Vec2& origin,
                        const Vec2& destination,
                        const Color& color,
                        float thickness = 1.0f,
                        float crLB      = 5.0f,
                        float crLT      = 5.0f,
                        float crRT      = 5.0f,
                        float crRB      = 5.0f,
                        CornerMode mode = CornerMode::Round);
    /// Draw a filled (optionally bordered) rectangle with independently rounded (or
    /// beveled) corners.
    void drawSolidCornerRect(const Vec2& origin,
                             const Vec2& destination,
                             const Color& fillColor,
                             const Color& borderColor,
                             float thickness = 1.0f,
                             float crLB      = 5.0f,
                             float crLT      = 5.0f,
                             float crRT      = 5.0f,
                             float crRB      = 5.0f,
                             CornerMode mode = CornerMode::Round);

    /// Draw a pie/wedge/arc. `startAngle`/`endAngle` are in degrees; a full 360-degree
    /// sweep draws as a circle. @see DrawMode for how fillColor/borderColor are used.
    void drawPie(const Vec2& center,
                float radius,
                float rotation,
                int startAngle,
                int endAngle,
                float scaleX,
                float scaleY,
                const Color& fillColor,
                const Color& borderColor,
                DrawMode drawMode = DrawMode::Outline,
                float thickness   = 1.0f);
    /// Same, with a single color used as the border/outline color and no fill.
    void drawPie(const Vec2& center,
                float radius,
                float rotation,
                int startAngle,
                int endAngle,
                float scaleX,
                float scaleY,
                const Color& color,
                DrawMode drawMode = DrawMode::Outline);

    /// Draw a Cardinal Spline curve through `controlPoints` (a stroke only, never filled).
    /// `closed` loops the control points so the curve wraps smoothly across the seam.
    void drawCardinalSpline(std::span<const Vec2> controlPoints, float tension, unsigned int segments,
                            const Color& color, float thickness = 1.0f, bool closed = false);
    /// A Cardinal Spline with tension fixed at 0.5 - the standard Catmull-Rom curve.
    void drawCatmullRom(std::span<const Vec2> points, unsigned int segments, const Color& color,
                        float thickness = 1.0f, bool closed = false);

    /** Clear the geometry in the node's buffers. */
    void clear();

    const BlendFunc& getBlendFunc() const override { return _blendFunc; }
    void setBlendFunc(const BlendFunc& blendFunc) override { _blendFunc = blendFunc; }

    float getThicknessScale() const { return _thicknessScale; }
    void setThicknessScale(float s) { _thicknessScale = s; }

    //
    // Advanced settings: an optional local transform (scale/pivot/rotation/position),
    // applied directly to every primitive's points on top of the Node's own transform -
    // matches DrawNode::applyLocalTransform()'s behavior, including that a zero rotation
    // skips the pivot step entirely. Disabled (identity, no-op) by default.
    //
    bool isLocalTransformEnabled() const { return _localTransformEnabled; }
    void setLocalTransformEnabled(bool e) { _localTransformEnabled = e; }

    const Vec2& getLocalScale() const { return _localScale; }
    void setLocalScale(const Vec2& s) { _localScale = s; }

    const Vec2& getLocalPivot() const { return _localPivot; }
    void setLocalPivot(const Vec2& p) { _localPivot = p; }

    float getLocalRotation() const { return _localRotation; }
    void setLocalRotation(float degrees)
    {
        _localRotation    = degrees;
        _localRotationRad = AX_DEGREES_TO_RADIANS(degrees);
    }

    const Vec2& getLocalPosition() const { return _localPosition; }
    void setLocalPosition(const Vec2& p) { _localPosition = p; }

    /// Stored but otherwise inert: unlike DrawNode, DrawNodeEx always builds one shared
    /// indexed buffer, so there is no separate "fast path" for this flag to select between.
    bool isPreserveDrawOrder() const { return _preserveDrawOrder; }
    void setPreserveDrawOrder(bool v) { _preserveDrawOrder = v; }

    /// Convenience: reset every advanced setting above to its default (disabled/identity).
    void resetAdvancedSettings()
    {
        _localTransformEnabled = false;
        _localScale            = Vec2(1.0f, 1.0f);
        _localPivot             = Vec2::zero;
        _localRotation          = 0.0f;
        _localRotationRad       = 0.0f;
        _localPosition          = Vec2::zero;
        _preserveDrawOrder      = false;
    }

    //
    // Current pen state: a default fill color/thickness/border color, used only by the
    // fill-color-less/thickness-less/border-color-less draw*() overloads below. The original
    // draw*() methods above are unaffected and still take every value explicitly. Node's own
    // setColor/getColor(Color32) are untouched - deliberately a different name so the two
    // never get confused with each other.
    //
    const Color& getFillColor() const { return _currentFillColor; }
    void setFillColor(const Color& color) { _currentFillColor = color; }

    float getThickness() const { return _currentThickness; }
    void setThickness(float thickness) { _currentThickness = thickness; }

    const Color& getBorderColor() const { return _currentBorderColor; }
    void setBorderColor(const Color& color) { _currentBorderColor = color; }

    /// Independent start/end cap style, applied by the pen-state drawLine()/drawPoly()
    /// overloads below (the first and last point of an open polyline; an interior join,
    /// or a closed shape's ring, has no caps and ignores these).
    EndStyle getCapStart() const { return _currentCapStart; }
    void setCapStart(EndStyle style) { _currentCapStart = style; }
    EndStyle getCapEnd() const { return _currentCapEnd; }
    void setCapEnd(EndStyle style) { _currentCapEnd = style; }
    /// Convenience: set both ends to the same style.
    void setEndStyle(EndStyle style) { _currentCapStart = _currentCapEnd = style; }

    /// Direct access to the built vertex buffer (position + texcoord + color), for
    /// advanced/procedural use. setVertices() does not touch the index buffer, so the
    /// caller is responsible for keeping vertex count and existing indices consistent.
    std::span<const V2F_T2F_C4F> getVertices() const { return {_vertices.data(), _vertices.size()}; }
    void setVertices(std::span<const V2F_T2F_C4F> vertices);

    //
    // Pen-state draw*() overloads: same shapes as above, but take color/thickness/
    // borderColor from the current pen state (see setFillColor/setThickness/setBorderColor)
    // instead of as explicit arguments. The explicit-argument overloads above still exist
    // unchanged; these are additional, not replacements.
    //
    void drawPoint(const Vec2& point, float pointSize);
    void drawPoints(std::span<const Vec2> points, float pointSize);

    /// Uses getCapStart()/getCapEnd() for the two end caps.
    void drawLine(const Vec2& from, const Vec2& to);

    void drawTriangle(const Vec2& p1, const Vec2& p2, const Vec2& p3);
    void drawSolidTriangle(const Vec2& p1, const Vec2& p2, const Vec2& p3);

    void drawRect(const Vec2& origin, const Vec2& destination);
    void drawSolidRect(const Vec2& origin, const Vec2& destination);

    /// When `closed` is false, uses getCapStart()/getCapEnd() for the polyline's two
    /// outer ends (interior joins stay round). `closed` has no ends, and ignores them.
    /// Either way, overlapping/self-intersecting segments merge into one clean outline
    /// instead of rendering as independently overlapping triangles - see buildOffsetStroke().
    void drawPoly(std::span<const Vec2> points, bool closed);
    void drawSolidPoly(std::span<const Vec2> points);

    void drawCircle(const Vec2& center, float radius, unsigned int segments = 0);
    void drawSolidCircle(const Vec2& center, float radius, unsigned int segments = 0);

    // Overrides
    void draw(const SceneRenderState& state, const Mat4& transform, uint32_t flags) override;

    DrawNodeEx();
    ~DrawNodeEx() override;
    bool init() override;

protected:
    void updateShader();
    void updateBlendState(CustomCommand& cmd);
    void updateUniforms(const SceneRenderState& state, const Mat4& transform, CustomCommand& cmd);
    void updateBuffers();

    // --- geometry builders: append into _vertices/_indices or _points --------------
    uint32_t addVertex(const Vec2& pos, const Vec2& normal, const Color& color);
    void addTriangle(uint32_t i0, uint32_t i1, uint32_t i2);
    void addQuad(uint32_t i0, uint32_t i1, uint32_t i2, uint32_t i3);

    void buildFillPoly(std::span<const Vec2> points, const Color& color);
    void buildStrokeRing(std::span<const Vec2> points, const Color& color, float thickness);
    void buildThickLine(const Vec2& a, const Vec2& b, const Color& color, float thickness, EndStyle capStart, EndStyle capEnd);

    // Offsets `pointsIn` outward/inward by half of `thickness` via Clipper2's path-offset
    // engine (which unions internally as it offsets), instead of hand-rolled miter math -
    // this is what lets overlapping/self-intersecting stroke segments (a bowtie ring, a
    // polyline that crosses itself) merge into one clean, non-double-blended outline rather
    // than rendering as independently overlapping triangles. `closed` selects a joined ring
    // (both sides offset, normally producing an outer boundary + an inner hole); otherwise
    // the path is treated as open and capped at both ends with `capStyle`. Used whenever a
    // uniform cap style makes the single-pass Clipper2 offset applicable; buildThickLine()
    // remains the fallback for a mixed capStart/capEnd pair, which Clipper2 can't express
    // in one offset call.
    void buildOffsetStroke(std::span<const Vec2> pointsIn, const Color& color, float thickness, bool closed,
                            EndStyle capStyle);

    // Appends the boundary of a rounded (or beveled) rectangle - all 4 corners' arcs plus
    // the 4 straight edges between them - as ONE seamless closed contour, into `out`.
    // Used by drawCornerRect()/drawSolidCornerRect(); `out` can then go straight through
    // drawPoly()/drawSolidPoly() like any other polygon.
    static void buildRoundedRectPoints(const Vec2& origin, const Vec2& destination, float crLB, float crLT,
                                        float crRT, float crRB, CornerMode mode, tlx::pod_vector<Vec2>& out);

    static std::span<const Vec2> unitCircleLUT(unsigned int segments);
    void appendCircleRing(const Vec2& center, float radius, unsigned int segments, tlx::pod_vector<Vec2>& out) const;

    // Applies the optional "advanced settings" local transform to a single point, or to a
    // whole span (written into the reusable `_pointScratch` buffer, mirroring DrawNode's
    // _transform()/applyLocalTransform()). Every explicit-argument draw*() method below
    // routes its input points through one of these before building geometry; a no-op when
    // isLocalTransformEnabled() is false.
    Vec2 applyLocalTransform(const Vec2& p) const;
    std::span<const Vec2> applyLocalTransform(std::span<const Vec2> points);

    BlendFunc _blendFunc = BlendFunc::ALPHA_PREMULTIPLIED;
    float _thicknessScale{1.0f};

    // Advanced settings: optional local transform, applied by applyLocalTransform() above.
    Vec2 _localScale{1.0f, 1.0f};
    Vec2 _localPivot{0.0f, 0.0f};
    float _localRotation{0.0f};
    float _localRotationRad{0.0f};
    Vec2 _localPosition{0.0f, 0.0f};
    bool _localTransformEnabled{false};
    bool _preserveDrawOrder{false};

    // Current pen state, used only by the pen-state draw*() overloads.
    Color _currentFillColor{Color::white};
    float _currentThickness{1.0f};
    Color _currentBorderColor{0, 0, 0, 0};
    EndStyle _currentCapStart{EndStyle::Round};
    EndStyle _currentCapEnd{EndStyle::Round};

    bool _geometryDirty{true};
    bool _pointsDirty{true};

    // Shared indexed buffer for ALL fill + stroke geometry: one draw call per node.
    tlx::pod_vector<V2F_T2F_C4F> _vertices;
    tlx::pod_vector<uint32_t> _indices;
    tlx::pod_vector<uint16_t> _indexScratch16;  // reused scratch for the U_SHORT upload path

    // Points use their own (unindexed) command, same as DrawNode, since GL_POINTS
    // primitives don't benefit from indexing.
    tlx::pod_vector<V2F_T2F_C4F> _points;

    CustomCommand _triCommand;
    CustomCommand _pointCommand;

    // Reused across calls to avoid the per-primitive heap allocation DrawNode::_transform() makes.
    tlx::pod_vector<Vec2> _pointScratch;

private:
    AX_DISALLOW_COPY_AND_ASSIGN(DrawNodeEx);
};

/** @} */
}  // namespace ax
