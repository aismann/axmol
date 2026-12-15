/****************************************************************************
Copyright (c) 2019-present Simdsoft Limited.

https://axmol.dev/

SPDX-License-Identifier: MIT
****************************************************************************/
#include "DrawNodeExTest.h"

using namespace ax;

namespace
{
// A 5-point star outline, used to exercise the concave-polygon path of
// drawPoly/drawSolidPoly (DrawNode) and drawPoly/drawSolidPoly (DrawNodeEx).
std::vector<Vec2> buildStarPoints(const Vec2& center, float innerRadius, float outerRadius, int spikes)
{
    std::vector<Vec2> pts;
    pts.reserve(spikes * 2);
    const float step = AX_DEGREES_TO_RADIANS(360.0f / (spikes * 2));
    for (int i = 0; i < spikes * 2; ++i)
    {
        float radius = (i % 2 == 0) ? outerRadius : innerRadius;
        float angle  = step * i - AX_DEGREES_TO_RADIANS(90.0f);
        pts.emplace_back(center.x + radius * cosf(angle), center.y + radius * sinf(angle));
    }
    return pts;
}
}  // namespace

DrawNodeExTests::DrawNodeExTests()
{
    ADD_TEST_CASE(DrawNodeExCompareTest);
}

DrawNodeExCompareTest::DrawNodeExCompareTest()
{
    auto director = Director::getInstance();
    auto origin   = director->getVisibleOrigin();
    auto size     = director->getVisibleSize();

    const float colWidth  = size.width / 2.0f;
    const float colHeight = size.height;

    // Left half: the original DrawNode, used as the visual reference.
    auto drawNode = DrawNode::create();
    addChild(drawNode);
    drawWithDrawNode(drawNode, Vec2(origin.x, origin.y), colWidth, colHeight);

    auto leftLabel = Label::createWithSystemFont("DrawNode (original)", "Arial", 20);
    leftLabel->setPosition(origin.x + colWidth / 2.0f, origin.y + colHeight - 20);
    leftLabel->setColor(Color32::yellow);
    addChild(leftLabel);

    // Right half: the new DrawNodeEx, drawing the same shapes at the same
    // relative offsets so the two columns line up for a direct comparison.
    auto drawNodeEx = DrawNodeEx::create();
    addChild(drawNodeEx);
    drawWithDrawNodeEx(drawNodeEx, Vec2(origin.x + colWidth, origin.y), colWidth, colHeight);

    auto rightLabel = Label::createWithSystemFont("DrawNodeEx (new)", "Arial", 20);
    rightLabel->setPosition(origin.x + colWidth + colWidth / 2.0f, origin.y + colHeight - 20);
    rightLabel->setColor(Color32::yellow);
    addChild(rightLabel);

    // Divider between the two columns.
    auto divider = DrawNode::create();
    divider->drawLine(Vec2(origin.x + colWidth, origin.y), Vec2(origin.x + colWidth, origin.y + colHeight),
                       Color(128, 128, 128, 255), 1.0f);
    addChild(divider);
}

void DrawNodeExCompareTest::drawWithDrawNode(DrawNode* dn, const Vec2& anchor, float colWidth, float colHeight)
{
    const float cx = anchor.x + colWidth * 0.5f;
    const float row = colHeight / 7.0f;

    // 1) points
    Vec2 points[5];
    for (int i = 0; i < 5; ++i)
        points[i] = Vec2(cx - 60 + i * 30, anchor.y + row * 1.0f);
    dn->drawPoints(points, 5, 6.0f, Color::white);

    // 2) lines with the three cap styles
    float lineY = anchor.y + row * 2.0f;
    dn->drawLine(Vec2(cx - 70, lineY + 20), Vec2(cx + 70, lineY + 20), Color::red, 10.0f, DrawNode::EndStyle::Round,
                 DrawNode::EndStyle::Round);
    dn->drawLine(Vec2(cx - 70, lineY), Vec2(cx + 70, lineY), Color::green, 10.0f, DrawNode::EndStyle::Square,
                 DrawNode::EndStyle::Square);
    dn->drawLine(Vec2(cx - 70, lineY - 20), Vec2(cx + 70, lineY - 20), Color::blue, 10.0f, DrawNode::EndStyle::Butt,
                 DrawNode::EndStyle::Butt);

    // 3) triangle outline + filled triangle
    float triY = anchor.y + row * 3.0f;
    dn->drawTriangle(Vec2(cx - 70, triY - 25), Vec2(cx - 20, triY + 25), Vec2(cx - 20, triY - 25), Color::white,
                      2.0f);
    dn->drawSolidTriangle(Vec2(cx + 20, triY - 25), Vec2(cx + 70, triY - 25), Vec2(cx + 70, triY + 25),
                           Color::orange, Color::white, 2.0f);

    // 4) rect outline + filled rect
    float rectY = anchor.y + row * 4.0f;
    dn->drawRect(Vec2(cx - 70, rectY - 25), Vec2(cx - 20, rectY + 25), Color::white, 2.0f);
    dn->drawSolidRect(Vec2(cx + 20, rectY - 25), Vec2(cx + 70, rectY + 25), Color::orange, 2.0f,
                       Color::white);

    // 5) star-shaped polygon outline + filled (concave) polygon
    float starY = anchor.y + row * 5.0f;
    auto outline = buildStarPoints(Vec2(cx - 45, starY), 15.0f, 35.0f, 5);
    dn->drawPoly(outline.data(), (unsigned int)outline.size(), true, Color::white, 2.0f);
    auto filled = buildStarPoints(Vec2(cx + 45, starY), 15.0f, 35.0f, 5);
    dn->drawSolidPoly(filled.data(), (unsigned int)filled.size(), Color::orange, 2.0f, Color::white);

    // 6) circle outline + filled circle
    float circleY = anchor.y + row * 6.0f;
    dn->drawCircle(Vec2(cx - 45, circleY), 35.0f, Color::white, 2.0f);
    dn->drawSolidCircle(Vec2(cx + 45, circleY), 35.0f, 0.0f, 36, 1.0f, 1.0f, Color::orange, 2.0f,
                         Color::white);
}

void DrawNodeExCompareTest::drawWithDrawNodeEx(DrawNodeEx* dn, const Vec2& anchor, float colWidth, float colHeight)
{
    const float cx  = anchor.x + colWidth * 0.5f;
    const float row = colHeight / 7.0f;

    // 1) points
    std::vector<Vec2> points;
    for (int i = 0; i < 5; ++i)
        points.emplace_back(cx - 60 + i * 30, anchor.y + row * 1.0f);
    dn->drawPoints(points, 6.0f, Color::white);

    // 2) lines with the three cap styles
    float lineY = anchor.y + row * 2.0f;
    dn->drawLine(Vec2(cx - 70, lineY + 20), Vec2(cx + 70, lineY + 20), Color::red, 10.0f, DrawNodeEx::EndStyle::Round,
                 DrawNodeEx::EndStyle::Round);
    dn->drawLine(Vec2(cx - 70, lineY), Vec2(cx + 70, lineY), Color::green, 10.0f, DrawNodeEx::EndStyle::Square,
                 DrawNodeEx::EndStyle::Square);
    dn->drawLine(Vec2(cx - 70, lineY - 20), Vec2(cx + 70, lineY - 20), Color::blue, 10.0f, DrawNodeEx::EndStyle::Butt,
                 DrawNodeEx::EndStyle::Butt);

    // 3) triangle outline + filled triangle
    float triY = anchor.y + row * 3.0f;
    dn->drawTriangle(Vec2(cx - 70, triY - 25), Vec2(cx - 20, triY + 25), Vec2(cx - 20, triY - 25), Color::white,
                      2.0f);
    dn->drawSolidTriangle(Vec2(cx + 20, triY - 25), Vec2(cx + 70, triY - 25), Vec2(cx + 70, triY + 25),
                           Color::orange, Color::white, 2.0f);

    // 4) rect outline + filled rect
    float rectY = anchor.y + row * 4.0f;
    dn->drawRect(Vec2(cx - 70, rectY - 25), Vec2(cx - 20, rectY + 25), Color::white, 2.0f);
    dn->drawSolidRect(Vec2(cx + 20, rectY - 25), Vec2(cx + 70, rectY + 25), Color::orange, 2.0f,
                       Color::white);

    // 5) star-shaped polygon outline + filled (concave) polygon
    float starY  = anchor.y + row * 5.0f;
    auto outline = buildStarPoints(Vec2(cx - 45, starY), 15.0f, 35.0f, 5);
    dn->drawPoly(outline, true, Color::white, 2.0f);
    auto filled = buildStarPoints(Vec2(cx + 45, starY), 15.0f, 35.0f, 5);
    dn->drawSolidPoly(filled, Color::orange, 2.0f, Color::white);

    // 6) circle outline + filled circle
    float circleY = anchor.y + row * 6.0f;
    dn->drawCircle(Vec2(cx - 45, circleY), 35.0f, Color::white, 2.0f);
    dn->drawSolidCircle(Vec2(cx + 45, circleY), 35.0f, Color::orange, 2.0f, Color::white);
}

std::string DrawNodeExCompareTest::title() const
{
    return "DrawNode vs DrawNodeEx";
}

std::string DrawNodeExCompareTest::subtitle() const
{
    return "Same primitives, left = DrawNode, right = DrawNodeEx";
}
