/****************************************************************************
Copyright (c) 2017-2018 Xiamen Yaji Software Co., Ltd.
Copyright (c) 2019-present Simdsoft Limited.

https://axmol.dev/

SPDX-License-Identifier: MIT
****************************************************************************/
#pragma once

#include "axmol/axmol.h"
#include "axmol/ui/CocosGUI.h"
#include "../BaseTest.h"
#include "DrawNodeEx/DrawNodeEx.h"

DEFINE_TEST_SUITE(DrawNodeTests4);

class DrawNodeBaseTest4 : public TestCase
{

protected:
    enum drawMethodes
    {
        Line = 0,
        Rect,
        Circle,
        QuadBezier,
        CubicBezier,
        CardinalSpline,
        CatmullRom,
        Poly,
        Polygon,
        Dot,
        Point,
        Points,
        Triangle,
        Segment,
        SolidTriangle,
        SolidCircle,
        SolidPoly,
        SolidRect,
        Star,
        SolidStar,
        LAST
    };

    std::string drawMethods[drawMethodes::LAST] = {
        "drawLine",
        "drawRect",
        "drawCircle",
        "drawQuadBezier",
        "drawCubicBezier",
        "drawCardinalSpline",
        "drawCatmullRom",
        "drawPoly",
        "drawPolygon",
        "drawDot",
        "drawPoint",
        "drawPoints",
        "draw(Colored)Triangle",
        "drawSegment",
        "drawSolidTriangle",
        "drawSolidCircle",
        "drawSolidPoly",
        "drawSolidRect",
        "drawStar",
        "drawSolidStar",
    };

public:
    DrawNodeBaseTest4();

    void update(float dt) override;
    void onDrawImGui();
    void onExit() override;
    void onEnter() override;

    virtual std::string title() const override;
    void drawDirection(const ax::Vec2* vec, const int size, ax::Vec2 offset);

    int _color;    //
    float _count;  //
    bool _transparent;
    float _nodeScale;         // drawNode->getScale;
    ax::Vec2 _localePos;      // drawNode->_localPosition
    ax::Vec2 _localePivot;    // drawNode->_localPivot
    ax::Vec2 _localeScale;    // drawNode->_localScale
    float _localeThickScale;  // drawNode->_thicknessScale
    float thickness;
    float _localeRotation;  // drawNode->_localRotation
    float _angelStart;      // angle start
    float _angelEnd;        // angle end
    bool _drawOrder;
    bool _transform;
    int flagGUI        = -1;
    ax::Scene* _target = nullptr;

    // using from https://github.com/intmainreturn00/AwesomeNode/
    void generateDataPoints();

    ax::PointArray* pts  = nullptr;
    ax::PointArray* pts2 = nullptr;
    float defY, defY2, dev;
    const int n      = 50;
    const int grid   = 10;
    const int margin = 20;
    ax::Size screen;
    ax::Vec2 sixth;

protected:
    int _currentSeletedItemIndex = 0;

    // DrawNodeEx stuff
    ax::DrawNodeEx* drawNode = nullptr;
    ax::DrawNodeEx* drawNodeArray[100];  // max 100

    // Window stuff
    ax::Vec2 origin;
    ax::Vec2 size;
    ax::Vec2 center;
};

class DrawNodePictureTest4 : public DrawNodeBaseTest4
{
public:
    CREATE_FUNC(DrawNodePictureTest4);

    DrawNodePictureTest4();

    virtual std::string title() const override;
    virtual std::string subtitle() const override;
    void update(float dt) override;
};

const int NUM_POINTS4 = 10000;
class DrawNodeJellyFishTest4 : public DrawNodeBaseTest4
{
public:
    CREATE_FUNC(DrawNodeJellyFishTest4);

    DrawNodeJellyFishTest4();

    virtual std::string title() const override;
    virtual std::string subtitle() const override;
    void update(float dt) override;
    void CalculatePoint(float x, float y, float t, float& px, float& py);
    void DrawFrame();
    void UpdateJellyPoints();

private:
    ax::Vec2 dots[NUM_POINTS4];
};

class DrawNodeMorphTest_SolidPolygon4 : public DrawNodeBaseTest4
{
public:
    CREATE_FUNC(DrawNodeMorphTest_SolidPolygon4);

    DrawNodeMorphTest_SolidPolygon4();

    virtual std::string title() const override;
    virtual std::string subtitle() const override;
    void update(float dt) override;
    void onEnter() override;

private:
    ax::Vec2* verticesObj1[100];
    ax::Vec2* verticesObj2[100];
    ax::Vec2* verticesObjMorph[100];
    ax::Color color[100];
    float rad[100];
    bool state[100];
    int oldCount = 0;

    int segments = 40;
};

class DrawNodeMorphTest_Polygon4 : public DrawNodeBaseTest4
{
public:
    CREATE_FUNC(DrawNodeMorphTest_Polygon4);

    DrawNodeMorphTest_Polygon4();

    virtual std::string title() const override;
    virtual std::string subtitle() const override;
    void update(float dt) override;
    void onEnter() override;

private:
    ax::Vec2* verticesObj1[100];
    ax::Vec2* verticesObj2[100];
    ax::Vec2* verticesObjMorph[100];
    ax::Color color[100];
    float rad[100];
    bool state[100];
    int oldCount = 0;

    int segments = 40;
};

class DrawNodeLineDrawTest4 : public DrawNodeBaseTest4
{
public:
    CREATE_FUNC(DrawNodeLineDrawTest4);

    DrawNodeLineDrawTest4();

    virtual std::string title() const override;
    virtual std::string subtitle() const override;

    void update(float dt) override;
    void onEnter() override;
};

class DrawNodeVersionsTest4 : public DrawNodeBaseTest4
{
public:
    CREATE_FUNC(DrawNodeVersionsTest4);

    DrawNodeVersionsTest4();
    void drawDirection(const ax::Vec2* vec, const int size, ax::Vec2 offset);

    virtual std::string title() const override;
    virtual std::string subtitle() const override;
    void update(float dt) override;

private:
    ax::Vec2 center;
};

class DrawNodeFilledPolygonTest4 : public DrawNodeBaseTest4
{
public:
    CREATE_FUNC(DrawNodeFilledPolygonTest4);

    DrawNodeFilledPolygonTest4();

    virtual std::string title() const override;
    virtual std::string subtitle() const override;
};

class DrawNodePieTest4 : public DrawNodeBaseTest4
{
public:
    CREATE_FUNC(DrawNodePieTest4);

    DrawNodePieTest4();

    virtual std::string title() const override;
    virtual std::string subtitle() const override;

    void update(float dt) override;
    void onEnter() override;
};

class DrawNodeMethodsTest4 : public DrawNodeBaseTest4
{

public:
    CREATE_FUNC(DrawNodeMethodsTest4);

    DrawNodeMethodsTest4();

    virtual std::string title() const override;
    virtual std::string subtitle() const override;

    void update(float dt) override;
    void onEnter() override;

    void drawAll();

private:
    ax::ui::ListView* createListView();

    ax::Vec2* verticess;

    int count = 1;

    ax::Label* labelRound;
    ax::Label* labelSquare;
    ax::Label* labelButt;

    ax::ui::RadioButtonGroup* _radioButtonGroup;
    int selectedRadioButton;
};

class DrawNodeAxmolTest24 : public DrawNodeBaseTest4
{
public:
    CREATE_FUNC(DrawNodeAxmolTest24);

    DrawNodeAxmolTest24();
    void onChangedRadioButtonSelect(ax::Object* sender, ax::ui::RadioButton::EventType type);

    virtual std::string title() const override;
    virtual std::string subtitle() const override;
    void update(float dt) override;
    void drawAllv2(ax::DrawNodeEx* drawNode, bool drawOrder);
    void drawAllv1(ax::DrawNodeEx* drawNode);

private:
    ax::Vec2 s;

    ax::ui::RadioButtonGroup* _radioButtonGroup;
    int selectedRadioButton;
};

class DrawNodeIssueTester4 : public DrawNodeBaseTest4
{
public:
    CREATE_FUNC(DrawNodeIssueTester4);

    DrawNodeIssueTester4();

    virtual std::string title() const override;
    virtual std::string subtitle() const override;

    void update(float dt) override;
    void onEnter() override;
};

class DrawNodeSpLinesTest4 : public DrawNodeBaseTest4
{
public:
    CREATE_FUNC(DrawNodeSpLinesTest4);

    DrawNodeSpLinesTest4();

    virtual std::string title() const override;
    virtual std::string subtitle() const override;

    void update(float dt) override;
};

class DrawNodeCircleTest4 : public DrawNodeBaseTest4
{
public:
    CREATE_FUNC(DrawNodeCircleTest4);

    DrawNodeCircleTest4();

    virtual std::string title() const override;
    virtual std::string subtitle() const override;
};

class DrawNodeCornerRectTest4 : public DrawNodeBaseTest4
{
public:
    CREATE_FUNC(DrawNodeCornerRectTest4);

    DrawNodeCornerRectTest4();

    std::string title() const override;
    std::string subtitle() const override;
};

class DrawNodeSolidCornerRectTest4 : public DrawNodeBaseTest4
{
public:
    CREATE_FUNC(DrawNodeSolidCornerRectTest4);

    DrawNodeSolidCornerRectTest4();

    std::string title() const override;
    std::string subtitle() const override;
};

class DrawNodeSolidCircleTest4 : public DrawNodeBaseTest4
{
public:
    CREATE_FUNC(DrawNodeSolidCircleTest4);

    DrawNodeSolidCircleTest4();
    void showCircles();

    int objects = 100;

    virtual std::string title() const override;
    virtual std::string subtitle() const override;

private:
    int primitive = 0;
    std::chrono::microseconds duration;
    ax::Label* autoTestLabel = nullptr;
    ax::Rect rect;
};

class DrawNodePolygonTest4 : public DrawNodeBaseTest4
{
public:
    CREATE_FUNC(DrawNodePolygonTest4);

    DrawNodePolygonTest4();

    virtual std::string title() const override;
    virtual std::string subtitle() const override;
};

class DrawNodeSpLinesOpenClosedTest4 : public DrawNodeBaseTest4
{
public:
    CREATE_FUNC(DrawNodeSpLinesOpenClosedTest4);

    DrawNodeSpLinesOpenClosedTest4();

    virtual std::string title() const override;
    virtual std::string subtitle() const override;

    bool onPointerDown(ax::PointerEvent* event);
    void addNewControlPoint(ax::Vec2 p);
    void update(float dt) override;

private:
    ax::DrawNodeEx* drawNodeCP = nullptr;
    std::vector<ax::Vec2> points;
    ax::PointArray* array;
};

class DrawNodeButtonTest4 : public DrawNodeBaseTest4
{
public:
    CREATE_FUNC(DrawNodeButtonTest4);

    DrawNodeButtonTest4();

    virtual std::string title() const override;
    virtual std::string subtitle() const override;
};

class DrawNodeSideEffectTest4 : public DrawNodeBaseTest4
{
public:
    CREATE_FUNC(DrawNodeSideEffectTest4);

    DrawNodeSideEffectTest4();

    virtual std::string title() const override;
    virtual std::string subtitle() const override;

    void update(float dt) override;
    void onEnter() override;

    ax::DrawNodeEx* issue3094;
};

#if defined(AX_PLATFORM_PC)

const int GRID_W4 = 800;
const int GRID_H4 = 600;
class DrawNodeGameOfLifeTest4 : public DrawNodeBaseTest4
{
public:
    CREATE_FUNC(DrawNodeGameOfLifeTest4);

    DrawNodeGameOfLifeTest4();
    ~DrawNodeGameOfLifeTest4();

    virtual std::string title() const override;
    virtual std::string subtitle() const override;

    void update(float dt) override;

    int visibleSizeX;
    int visibleSizeY;

    bool* grid;
    bool* nextGrid;
    int* age;
    static const int colorCount = 10;
    ax::Color color[colorCount];
    tlx::pod_vector<ax::Vec2> arrea[colorCount];
};

class CandyMixEeffect4 : public DrawNodeBaseTest4
{
public:
    CREATE_FUNC(CandyMixEeffect4);

    CandyMixEeffect4();

    virtual std::string title() const override;
    virtual std::string subtitle() const override;

    void update(float dt) override;
    void renderLine(float x1, float x2, float y, ax::Color color, float angle);

private:
    std::vector<ax::Vec2> points;
    ax::PointArray* array;
};
#endif
