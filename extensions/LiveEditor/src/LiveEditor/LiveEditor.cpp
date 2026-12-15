
//#include "LiveEditor/RSA.h"

#include "LiveEditor.h"

#include "LiveEditor/NativStuff.h"

#include "LiveEditor/FuncPtrsAll.h"
#include "LiveEditor/AxNode.h"
#include "LiveEditor/imguis/Asset.h"

#include "LiveEditor/imguis/Asset.h"

// Physics integration

#include "extensions/physics-nodes/src/physics-nodes/PhysicsDebugNode.h"
#include "extensions/physics-nodes/src/physics-nodes/PhysicsSprite.h"

#include "imgui_internal.h"
#include "ImGuiPresenter.h"

#include "extensions/SDFGen/src/SDFGen/SDFGen.h"

#include "axmol/axmol.h"
#include "axmol/ui/UIHelper.h"

#include "box2d/box2d.h"

#include <filesystem>
#include <iostream>
#include <stdlib.h>
#include <fstream>  // For file handling

#include <chrono>
#include <iomanip>
namespace fs = std::filesystem;

static int _id = 0;

// #if __has_include(<cxxabi.h>)
// #    define AX_HAS_CXXABI 1
// #    include <cxxabi.h>
// #endif

#include "fmt/format.h"
#include <memory>
#include <misc/cpp/imgui_stdlib.h>

using myFunPtr = std::function<void(ax::extension::LiveEditor&, AxNode*)>;
struct objectsStruct
{
    myFunPtr axObjectFunc;
    myFunPtr axObjectPrint;
    myFunPtr axObjectSettings;
    myFunPtr axObjectProperties;
};

const int axmolObjectsSize = 100;  // 92

// void print_Stuff();

int axmolObjects[axmolObjectsSize];

#define SCREEN_WIDTH  800
#define SCREEN_HEIGHT 450
// #define WINDOW_TITLE  "Asset Browser"

std::string DEMO_PATH = ".\\hd\\Images\\";

// static fs::path currentDir(DEMO_PATH);
// static std::string selectedFile;

NS_AX_EXT_BEGIN

// void on_folder_change(const fs::path& path)
//{
//     // for (auto& item : folderPreviewItems)
//     //{
//     //     UnloadTexture(std::get<1>(item));
//     // }
//     // folderPreviewItems.clear();
//
//     currentDir = path;
//     std::cout << "Folder changed to: " << currentDir.string() << std::endl;
//
//     // iterate over all files in the directory
//     for (const auto& entry : fs::directory_iterator(currentDir))
//     {
//         if (!entry.is_directory() && entry.path().extension() == ".obj")
//         {
//             // RenderTexture2D texture = LoadRenderTexture(64, 64);
//             // folderPreviewItems.emplace_back(std::make_tuple(entry.path().string(), texture.texture));
//
//             // Model model = LoadModel(entry.path().string().c_str());
//
//             // BeginTextureMode(texture);
//             // ClearBackground(Color(0, 0, 0, 0));
//             // BeginMode3D(folderPreviewCamera);
//
//             // DrawModel(model, Vector3{0.0f, 0.0f, 0.0f}, 1.0f, WHITE);
//
//             // EndMode3D();
//             // EndTextureMode();
//             // UnloadModel(model);
//         }
//     }
// }

// void on_file_select(const fs::path& path)
//{
//     selectedFile = path.string();
//     //   itemPreviewModel = LoadModel(selectedFile.c_str());
//
//     std::cout << "File selected: " << path.filename().string() << std::endl;
// }

namespace
{
LiveEditor* g_instance = nullptr;
}

LiveEditor* LiveEditor::getInstance()
{
    //   AXLOGD("=============  {}", __FUNCTION__);
    if (g_instance == nullptr)
    {
        g_instance = new LiveEditor();
        g_instance->init();
    }
    return g_instance;
}

void LiveEditor::destroyInstance()
{
    //   AXLOGD("=============  {}", __FUNCTION__);
    if (g_instance)
    {
        g_instance->close();
        g_instance->cleanup();
        delete g_instance;
        g_instance = nullptr;
    }
}

void LiveEditor::setFontPath(std::string_view fontPath)
{
    //   AXLOGD("=============  {}", __FUNCTION__);
    _fontPath = std::string(fontPath);
}

void LiveEditor::setFontSize(float fontSize)
{
    //   AXLOGD("=============  {}", __FUNCTION__);
    _fontSize = fontSize;
}

bool LiveEditor::init()
{
    //  AXLOGD("=============  {}", __FUNCTION__);
    if (!Scene::init())
    {
        return false;
    }
    ImGuiPresenter::getInstance()->enableDPIScale();
    _fontPath = FileUtils::getInstance()->fullPathForFilename("fonts/arial.ttf");
    _fontSize = ImGuiPresenter::DEFAULT_FONT_SIZE;

    _beforeNewSceneEventListener = Director::getInstance()->getEventDispatcher()->addCustomEventListener(
        Director::EVENT_BEFORE_SET_NEXT_SCENE, [this](CustomEvent*) {
        //  AXLOGD("=============  EVENT_BEFORE_SET_NEXT_SCENE");
        if (!_autoAddToScenes)
            return;

        getInstance()->close();
    });
    _afterNewSceneEventListener = Director::getInstance()->getEventDispatcher()->addCustomEventListener(
        Director::EVENT_AFTER_SET_NEXT_SCENE, [this](CustomEvent*) {
        //    AXLOGD("=============  EVENT_AFTER_SET_NEXT_SCENE");
        if (!_autoAddToScenes)
            return;

        getInstance()->openForCurrentScene();
    });

    _director        = Director::getInstance();
    _eventDispatcher = _director->getEventDispatcher();
    _windowSize      = _director->getCanvasSize();

    _visibleSize = _director->getVisibleSize();
    _origin      = _director->getVisibleOrigin();

    // _selectedAxNode->node                        = new Node();

    //    auto _touchesListener            = ax::EventListenerTouchAllAtOnce::create();
    //_touchesListener->onTouchesBegan = AX_CALLBACK_2(LiveEditor::onTouchesBegan, this);
    //    _touchesListener->onTouchesMoved = AX_CALLBACK_2(LiveEditor::onTouchesMoved, this);
    //_touchesListener->onTouchesEnded     = AX_CALLBACK_2(LiveEditor::onTouchesEnded, this);
    //_eventDispatcher->addEventListenerWithFixedPriority(_touchesListener, 1);

    auto _keyboardListener           = ax::EventListenerKeyboard::create();
    _keyboardListener->onKeyPressed  = AX_CALLBACK_1(LiveEditor::onKeyPressed, this);
    _keyboardListener->onKeyReleased = AX_CALLBACK_1(LiveEditor::onKeyReleased, this);
    _eventDispatcher->addEventListenerWithFixedPriority(_keyboardListener, 11);

    auto _mouseListener            = ax::PointerEventListener::create();
    _mouseListener->onPointerMove   = AX_CALLBACK_1(LiveEditor::onMouseMove, this);
    _mouseListener->onPointerUp     = AX_CALLBACK_1(LiveEditor::onMouseUp, this);
    _mouseListener->onPointerDown   = AX_CALLBACK_1(LiveEditor::onMouseDown, this);
    _mouseListener->onPointerScroll = AX_CALLBACK_1(LiveEditor::onMouseScroll, this);

    _eventDispatcher->addEventListenerWithFixedPriority(_mouseListener, 11);
    // if (_selectedAxNode)
    //{
    // }
    //_selectedAxNode->node = nullptr;
    //_selectedAxNode = nullptr;

    //   this->scheduleUpdate();
    return true;
}

#define RAND_LIMIT 32767
#define RAND_SEED  12345

// Global seed for simple random number generator. This is reset
// for each sample.
uint32_t g_seed = 20;
;

// Simple random number generator. Using this instead of rand()
// for cross platform determinism.
inline int RandomInt()
{
    // XorShift32 algorithm
    uint32_t x = g_seed;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    g_seed = x;

    // Map the 32-bit value to the range 0 to RAND_LIMIT
    return (int)(x % (RAND_LIMIT + 1));
}

// Random integer in range [lo, hi]
inline float RandomInt(int lo, int hi)
{
    return lo + RandomInt() % (hi - lo + 1);
}

// Random number in range [-1,1]
inline float RandomFloat()
{
    float r = (float)(RandomInt() & (RAND_LIMIT));
    r /= RAND_LIMIT;
    r = 2.0f * r - 1.0f;
    return r;
}

// Random floating point number in range [lo, hi]
inline float RandomFloat(float lo, float hi)
{
    float r = (float)(RandomInt() & (RAND_LIMIT));
    r /= RAND_LIMIT;
    r = (hi - lo) * r + lo;
    return r;
}

// Random vector with coordinates in range [lo, hi]
inline b2Vec2 RandomVec2(float lo, float hi)
{
    b2Vec2 v;
    v.x = RandomFloat(lo, hi);
    v.y = RandomFloat(lo, hi);
    return v;
}

b2Polygon RandomPolygon(float extent);

std::string LiveEditor::generateName(std::string name)
{
    std::string newName = name;

    // Entferne alle Zeichen, die keine Buchstaben oder Ziffern sind
    newName.erase(std::remove_if(newName.begin(), newName.end(),
                                 [](unsigned char c) {
        return !std::isalnum(c);  // Behalte Buchstaben, Ziffern und remove Leerzeichen
    }),
                  newName.end());

    // std::transform(newName.begin(), newName.begin() + 1, newName.begin(),
    //                [](unsigned char c) { return std::tolower(c); });
    //    type.append(newName);

    // if (newName.length() == 0)
    //{
    //     newName         = newName.substr(newName.find_last_of(":") + 1);
    //     std::string str = fmt::format("{}{}", newName, map[name.data()]);
    //     std::transform(str.begin(), str.begin() + 1, str.begin(), [](unsigned char c) { return std::tolower(c); });
    // }

    return newName;
}

bool LiveEditor::onMouseDown(PointerEvent* event)
{
    rotateOnly = false;
    scaleOnly  = false;

    moveXonly = false;
    moveYonly = false;

    PointerEvent* e     = event;
    // PointerEvent::getPoint() is in screen space (top-left origin, Y down);
    // convert to canvas space (bottom-left origin) to match node/world coordinates.
    auto mousePosition  = Director::getInstance()->screenToCanvas(e->getPoint());

    Vec2 pos = mousePosition;

    int RIGHT_MOUSE_BUTTON = 1;

    if (static_cast<int>(e->getButton()) == RIGHT_MOUSE_BUTTON)  // 0x0000000000000035
    {
        if (_selectedAxNode && _selectedAxNode->node)
        {
            float boxSize     = 30;
            float boxSizeHalf = boxSize / 2.0f;
            Vec2 posNode      = posCrosshair;
            Rect rectLeft     = Rect(posNode.x - 50, posNode.y - boxSizeHalf, boxSize, boxSize);
            Rect rectRight    = Rect(posNode.x + 50 - boxSize, posNode.y - boxSizeHalf, boxSize, boxSize);
            Rect rectDown     = Rect(posNode.x - boxSizeHalf, posNode.y - 50, boxSize, boxSize);
            Rect rectUp       = Rect(posNode.x - boxSizeHalf, posNode.y + 50 - boxSize, boxSize, boxSize);

            bool helpOn = false;
            if (helpOn)
            {
                auto drawn = DrawNode::create();
                drawn->setName("LIVE::EDITOR::DRAWN");
                _target->addChild(drawn, 10);
                drawn->drawRect(rectLeft.origin, rectLeft.origin + rectLeft.size, Color::red, 1);
                drawn->drawRect(rectDown.origin, rectDown.origin + rectDown.size, Color::blue, 1);
                drawn->drawRect(rectRight.origin, rectRight.origin + rectRight.size, Color::yellow, 1);
                drawn->drawRect(rectUp.origin, rectUp.origin + rectUp.size, Color::green, 1);
            }
            // Previously gated to _selectedAxNode->parent == _target, which left both axes
            // unlocked ("moves overall") for any node nested inside another node (e.g. a
            // Menu item) -- rotate/scale below are rightly ungated the same way.
            if (rectUp.containsPoint(mousePosition))
                moveYonly = true;
            else if (rectRight.containsPoint(mousePosition))
                moveXonly = true;
            if (rectLeft.containsPoint(mousePosition))
                rotateOnly = true;
            else if (rectDown.containsPoint(mousePosition))
                scaleOnly = true;

            if (grid.snap)
            {
                Vec2 p  = pos - grid.start;
                Vec2 p1 = p / grid.size;

                float xx = int(p.x) % int(grid.size.x);
                float yy = int(p.y) % int(grid.size.y);

                pos.x = round(grid.size.x) * round(p1.x);
                pos.y = round(grid.size.y) * round(p1.y);

                pos += grid.start;
            }
        }
    }
    //if (bezierPath.active)
    //{
    //    bezierPath.addNewControlPoint(pos);
    //    bezierPath.update();
    //}
    //if (spritePath.active)
    //{
    //    auto parent        = spritePath.drawNode->getParent();
    //    std::string typeID = typeid(*parent).name() + 6;
    //    if (typeID == "ax::Sprite")
    //    {
    //        auto axObject = (ax::Sprite*)parent;

    //        float scale = axObject->getScale();

    //        spritePath.addNewControlPoint(pos / scale);
    //        spritePath.update();
    //    }
    //}
    onMouseMove(event);
    return true;
}

void LiveEditor::update(float dt)
{
    //    AXLOGD("=============  {}", __FUNCTION__);
    //if (bezierPath.active)
    //{
    //    bezierPath.drawing();
    //}

    //if (spritePath.active)
    //{
    //    spritePath.drawing();
    //}
    _drawNode->clear();

    // if (physics)
    //{
    //     // It is recommended that a fixed time step is used with Box2D for stability
    //     // of the simulation, however, we are using a variable time step here.
    //     // You need to make an informed choice, the following URL is useful
    //     // http://gafferongames.com/game-physics/fix-your-timestep/

    //    // The number of sub-steps, increasing the sub-step count can increase accuracy. Typically 4.
    //    constexpr int subStepCount = 4;
    //    b2World_Step(world, dt, subStepCount);
    //}
}

bool LiveEditor::onMouseUp(PointerEvent* event)
{
    PointerEvent* e = event;
    std::string str = "Mouse Up detected, Key: ";
    return true;
}

bool LiveEditor::onMouseMove(PointerEvent* event)
{
    static Vec2 delta = Vec2(0, 0);
    static float dd   = -1.0f;
    PointerEvent* e   = event;
    // PointerEvent::getPoint() is in screen space (top-left origin, Y down);
    // convert to canvas space (bottom-left origin) to match node/world coordinates.
    mousePosition     = Director::getInstance()->screenToCanvas(e->getPoint());
    std::string str   = fmt::format("MousePosition:({},{})", mousePosition.x, mousePosition.y);
    //    moveObjects(mousePosition);

    Vec2 pos = mousePosition;

    dd = (delta.x > mousePosition.x || delta.y > mousePosition.y) ? -.1f : .1f;

    // PointerEvent::getButton() identifies the button that triggered THIS event, which for a
    // pure move event is None; check the held-buttons bitmask instead so dragging works.
    if (e->isButtonPressed(InputButton::Right))
    {
        if (_selectedAxNode && _selectedAxNode->node)
        {
            if (scaleOnly)
            {
                _selectedAxNode->node->setScale(_selectedAxNode->node->getScale() + scaleStep * dd);
            }
            else if (rotateOnly)
            {
                _selectedAxNode->node->setRotationSkewX(_selectedAxNode->node->getRotationSkewX() + rotationStep * dd);
                _selectedAxNode->node->setRotationSkewY(_selectedAxNode->node->getRotationSkewY() + rotationStep * dd);
            }
            else
            {
                if (moveXonly || moveYonly)
                {
                    // pos is in world/canvas space, but getPosition() is in the node's
                    // PARENT-local space -- mixing the two here (as before) fed a part-local,
                    // part-world point into convertToNodeSpaceLE()'s world->local conversion
                    // below, which only canceled out correctly when the parent had an
                    // identity transform. Convert the node's current position to world space
                    // first so the locked axis stays consistent with pos's space.
                    ax::Node* parent = _selectedAxNode->node->getParent();
                    Vec2 currentWorldPos = parent ? parent->convertToWorldSpace(_selectedAxNode->node->getPosition())
                                                   : _selectedAxNode->node->getPosition();
                    if (moveXonly)
                        pos.y = currentWorldPos.y;
                    else
                        pos.x = currentWorldPos.x;
                }

                if (grid.snap)
                {
                    Vec2 p  = pos - grid.start;
                    Vec2 p1 = p / grid.size;

                    float xx = int(p.x) % int(grid.size.x);
                    float yy = int(p.y) % int(grid.size.y);

                    pos.x = round(grid.size.x) * round(p1.x);
                    pos.y = round(grid.size.y) * round(p1.y);

                    pos += grid.start;  // + Vec2(xx, yy);
                }

                convertToNodeSpaceLE(pos);
                posCrosshair = pos;
                drawCrossAir();
            }
        }
    }
    delta = mousePosition;
    //if (bezierPath.active)
    //{
    //    if (bezierPath.arraySelectedIndex > -1)
    //    {
    //        bezierPath.points[bezierPath.arraySelectedIndex] = pos;
    //    }
    //    bezierPath.update();
    //}

    //if (spritePath.active)
    //{
    //    if (spritePath.arraySelectedIndex > -1)
    //    {
    //        spritePath.points[spritePath.arraySelectedIndex] = pos;
    //    }
    //    spritePath.update();
    //}
    return true;
}

void LiveEditor::convertToNodeSpaceLE(ax::Vec2 pos)
{
    ax::Node* parent = _selectedAxNode->node->getParent();
    if (parent)
    {
        posCrosshair = parent->convertToNodeSpace(pos);
        _selectedAxNode->node->setPosition(posCrosshair);
        posCrosshair = pos;
    }
    else
    {
        _selectedAxNode->node->setPosition(pos);
    }
}

bool LiveEditor::onMouseScroll(PointerEvent* event)
{
    float zOrder    = 2000;
    PointerEvent* e = event;
    //   AXLOGD("onMouseScroll detected, X:{}  Y:{}", e->getScrollX(), e->getScrollY());

    if (_selectedAxNode && _selectedAxNode->node)
    {
        int zOrder = _selectedAxNode->node->getLocalZOrder();
        zOrder += e->getScrollY();
        _selectedAxNode->node->setLocalZOrder(zOrder);
    }
    return true;
}

void LiveEditor::cleanup()
{
    //    AXLOGD("=============  {}", __FUNCTION__);
    axNodeList.clear();
    // if (_selectedAxNode)
    {
        _selectedAxNode->shadow = nullptr;
        _selectedAxNode->node   = nullptr;  // peei  delete !!!
        _selectedAxNode         = nullptr;
    }
    //  _propertyHandlers.clear();
    auto* eventDispatcher = Director::getInstance()->getEventDispatcher();
    eventDispatcher->removeEventListener(_beforeNewSceneEventListener);
    eventDispatcher->removeEventListener(_afterNewSceneEventListener);

    _beforeNewSceneEventListener = nullptr;
    _afterNewSceneEventListener  = nullptr;
}

void LiveEditor::drawDirection()
{
    // int nr = 0;
    // for (auto&& axNode : axNodeList)
    //{
    //     auto label = Label::createWithTTF(std::to_string(nr).c_str(), "fonts/Marker Felt.ttf", 10);
    //     _target->addChild(label);
    //     label->setPosition(axNode->node->getPosition());
    //     label->setColor(Color32::red);
    //     nr++;
    // }
}

void LiveEditor::loadNodeTree(Node* node, int index)
{
    static int nr = 0;

    if (!node)
        return;

    if (index == 0)
    {
        //    axNodeList.clear();
        nr = 0;
    }

    {  //// LiveEditor internas
        std::string typeID = typeid(*node).name() + 6;

        auto a = map.find(typeID);

        if (a._Ptr)
            map[typeID]++;
        else
            map[typeID] = 1;

        // show all ax::Objects
        //      AXLOGD("{}  {}  {}", index, typeID, node->getChildrenCount());

        //  {  // LiveEditor internas

        std::string type = node->getName().data();
        if (type.find("LIVE::EDITOR") != std::string::npos)
        {
            return;
        }
        // if (type.length() == 0)
        //{
        //     auto name       = typeID.substr(typeID.find_last_of(":") + 1);
        //     std::string str = fmt::format("{}{}", name, nr);
        //     node->setName(str);
        // }

        auto axNode = new AxNode;
        axNode->id  = nr++;

        axNode->parent = node->getParent();

        axNode->node    = node;
        axNode->axClass = new std::string(typeID);
        axNode->name    = new std::string(type);

        // axNode->shadow = new ax::Node;
        // axNode->shadow->setColor(axNode->node->getColor());
        // axNode->shadow->setLocalZOrder(axNode->node->getLocalZOrder());
        // axNode->shadow->setGlobalZOrder(axNode->node->getGlobalZOrder());

        //     axNodeList.emplace_back(axNode);
    }

    for (auto&& child : node->getChildren())
        if (child)
            scanNodeTree(child, ++index);
}

void LiveEditor::saveNodeTree(Node* node, int index)
{
    static int nr = 0;

    if (!node)
        return;

    if (index == 0)
    {
        //    axNodeList.clear();
        nr = 0;
    }

    {  //// LiveEditor internas
        std::string typeID = typeid(*node).name() + 6;

        auto a = map.find(typeID);

        if (a._Ptr)
            map[typeID]++;
        else
            map[typeID] = 1;

        // show all ax::Objects
        //      AXLOGD("{}  {}  {}", index, typeID, node->getChildrenCount());

        //  {  // LiveEditor internas

        std::string type = node->getName().data();
        if (type.find("LIVE::EDITOR") != std::string::npos)
        {
            return;
        }
        if (type.length() == 0)
        {
            auto name       = typeID.substr(typeID.find_last_of(":") + 1);
            std::string str = fmt::format("{}{}", name, nr);
        }

        auto axNode = new AxNode;
        axNode->id  = nr++;

        axNode->parent = node->getParent();

        axNode->node    = node;
        axNode->axClass = new std::string(typeID);
        axNode->name    = new std::string(type);

        // axNode->shadow = new ax::Node;
        // axNode->shadow->setColor(axNode->node->getColor());
        // axNode->shadow->setLocalZOrder(axNode->node->getLocalZOrder());
        // axNode->shadow->setGlobalZOrder(axNode->node->getGlobalZOrder());

        //     axNodeList.emplace_back(axNode);
    }

    for (auto&& child : node->getChildren())
        if (child)
            scanNodeTree(child, ++index);
}

void LiveEditor::scanNodeTree(Node* node, int index)
{
    static int nr = 0;

    if (!node)
        return;

    if (index == 0)
    {
        axNodeList.clear();
        nr = 0;
    }

    {  //// LiveEditor internas
        std::string typeID = typeid(*node).name() + 6;

        auto a = map.find(typeID);

        if (a._Ptr)
            map[typeID]++;
        else
            map[typeID] = 1;

        // show all ax::Objects
        //      AXLOGD("{}  {}  {}", index, typeID, node->getChildrenCount());

        //  {  // LiveEditor internas

        std::string type = node->getName().data();
        if (type.find("LIVE::EDITOR") != std::string::npos)
        {
            return;
        }
        // if (type.length() == 0)
        //{
        //     auto name = typeID.substr(typeID.find_last_of(":") + 1);
        //     std::transform(name.begin(), name.end(), name.begin(), [](unsigned char c) { return std::tolower(c); });
        //     std::string str = fmt::format("{}{}", name, nr);
        //     node->setName(str);
        // }

        auto axNode = new AxNode;
        axNode->id  = nr++;

        axNode->parent = node->getParent();

        axNode->node    = node;
        axNode->axClass = new std::string(typeID);
        axNode->name    = new std::string(type);

        // axNode->shadow = new ax::Node;
        // axNode->shadow->setColor(axNode->node->getColor());
        // axNode->shadow->setLocalZOrder(axNode->node->getLocalZOrder());
        // axNode->shadow->setGlobalZOrder(axNode->node->getGlobalZOrder());

        axNodeList.emplace_back(axNode);
    }

    for (auto&& child : node->getChildren())
        if (child)
            scanNodeTree(child, ++index);
}

void LiveEditor::createObjectTree(const Node* node, int index)
{
    static bool visible = true;

    auto flags = ImGuiTreeNodeFlags_SpanAvailWidth | ImGuiTreeNodeFlags_SpanFullWidth;
    //|        ImGuiTreeNodeFlags_DefaultOpen;
    //|                 ImGuiTreeNodeFlags_Framed;
    if (_selectedAxNode->node == node)
        flags |= ImGuiTreeNodeFlags_Selected;

    if (node->getChildrenCount() == 0)
        flags |= ImGuiTreeNodeFlags_Leaf;

    bool open = ImGui::TreeNodeEx(node, flags, "%s", node->getName().data());  // axNodeList[index]->axClass->c_str());

    if (open)
    {
        ImGui::SameLine();
        ImGui::Checkbox("##", &visible);
        for (auto&& child : node->getChildren())
            DrawNodeTree(child, ++index);

        ImGui::TreePop();
    }
}

void LiveEditor::DrawNodeTree(Node* node, int index)
{
    static bool visible = true;

    auto flags = ImGuiTreeNodeFlags_SpanAvailWidth | ImGuiTreeNodeFlags_SpanFullWidth;
    //|        ImGuiTreeNodeFlags_DefaultOpen;
    //|                 ImGuiTreeNodeFlags_Framed;
    if (_selectedAxNode->node == node)
        flags |= ImGuiTreeNodeFlags_Selected;

    if (node->getChildrenCount() == 0)
        flags |= ImGuiTreeNodeFlags_Leaf;

    bool open = ImGui::TreeNodeEx(node, flags, "%s", node->getName().data());  // axNodeList[index]->axClass->c_str());

    if (open)
    {
        ImGui::SameLine();
        ImGui::Checkbox("##", &visible);
        for (auto&& child : node->getChildren())
            DrawNodeTree(child, ++index);

        ImGui::TreePop();
    }
}

void LiveEditor::createXMLTree(Node* node, int index)
{
    static int nr = 0;

    static bool visible = true;

    if (!node)
        return;

    if (index == 0)
    {
        // for (auto&& obj : axNodeList)
        //{
        //     AX_SAFE_DELETE(obj->node);
        //     AX_SAFE_DELETE(obj->shadow);
        //     AX_SAFE_DELETE(obj->axClass);
        //     AX_SAFE_DELETE(obj->axClassParent);
        //     AX_SAFE_DELETE(obj->parent);
        //     AX_SAFE_DELETE(obj->infoExtern);
        //     AX_SAFE_DELETE(obj->infoIntern);
        //     AX_SAFE_DELETE(obj->name);
        //     AX_SAFE_DELETE(obj->nameParent);
        // }
        axNodeList.clear();
        resetCounters = true;
        nr = 0;
    }

    //  {  // LiveEditor internas
    std::string name = node->getName().data();
    if (name.find("LIVE::EDITOR") != std::string::npos)
        return;

    //    AXLOGD("== = > name : {}", name);
    AxNode* axNode     = new AxNode;
    //  axNode->infoIntern = new std::string("");
    axNode->parent     = node->getParent();
    axNode->node       = node;

    axNode->axClass    = new std::string((typeid(*node).name() + 6));
    std::string typeID = typeid(*node).name() + 6;
    axNode->id         = nr++;
//    std::string scene  = "";
    if (typeID.contains("ax::"))
    {
        auto result = functionMap.find(typeID);
        if (result != functionMap.end())
        {
            functionMap[typeID].axObjectSettings(*this, axNode);
        }
        else
        {
            AXLOGD("Not Supported Object: {}", typeID.data());
            // std::string scene = "";
            //scene.append(typeID.c_str());
            //axNode->node->setName(scene);
        }
    }
    else
    {
        ax::Scene* aa = dynamic_cast<ax::Scene*>(node);

        if (aa)
        {
         //   AXLOGD("ax::Scene*  {}", aa->getName());
            axNode->axClass = new std::string("ax::Scene");
            axNode->infoIntern = new std::string(aa->getName());
            std::string typeID = "ax::Scene";
            scene = name.data();
        }
 //       scene.append(typeID.c_str());
        axNode->node->setName(typeID);
    }

    std::string newName = node->getName().data();
    axNode->name        = &newName;
    node->setName(newName.data());
    // axNode->shadow = axNode->node;

    axNode->shadow = new ax::Node();
    globalSettings(axNode, 333);

    axNodeList.emplace_back(axNode);

    auto flags = ImGuiTreeNodeFlags_SpanAvailWidth | ImGuiTreeNodeFlags_SpanFullWidth;
    if (_selectedAxNode && _selectedAxNode->node == node)
    {
        flags |= ImGuiTreeNodeFlags_Selected;
    }

    if (node->getChildrenCount() == 0)
        flags |= ImGuiTreeNodeFlags_Leaf;

    visible = node->isVisible();

    //   if (nr == 1)
    //{
    //    ax::Scene* aa = dynamic_cast<ax::Scene*>(node);
    //    if (aa)
    //    {
    //        AXLOGD("ax::Scene*  {}", aa->getName());
    //        //  axNode->infoIntern = "ax::Scene";
    //        scene              = name.data();
    //    }
    //}

    ImGui::SetNextItemOpen(true, ImGuiCond_Once);
    //   std::string str = fmt::format("{}", name);
    bool open = false;
    //if (axNode->infoIntern && axNode->infoIntern->size() > 0)
    //{
    //    open = ImGui::TreeNodeEx(node, flags, "%s '%s'", name.data(), axNode->infoIntern->data());
    //}
    //else
        open = ImGui::TreeNodeEx(node, flags, "%s", name.data());

    if (ImGui::IsItemClicked())
    {
        _selectedAxNode    = axNode;
        ax::Vec2 nodepos   = _selectedAxNode->node->getPosition();
        ax::Vec2 parentpos = ax::Vec2::zero;

        ax::Node* parent = _selectedAxNode->node->getParent();
        if (parent)
        {
            parentpos = parent->getPosition();
            nodepos   = parent->convertToWorldSpace(nodepos);
        }
        posCrosshair = nodepos;
        drawCrossAir();
    }

    if (open)
    {
        if (ImGui::BeginPopupContextItem())
        {
            if (ImGui::MenuItem("Print"))
            {
                if (_selectedAxNode != nullptr)
                {
                    outHPP = "";
                    outCPP = "";
                    AXLOGD("Print:  '{}'", _selectedAxNode->axClass->data());
                    functionMap[_selectedAxNode->axClass->data()].axObjectPrint(*this, _selectedAxNode);
                    AXLOGD("-V------");
                    AXLOGD("\n{}\n", outHPP);
                    AXLOGD("-------");
                    AXLOGD("\n{}\n", outCPP);
                    AXLOGD("-^------");
                }
            }
            if (ImGui::MenuItem("Delete"))
            {
                if (_selectedAxNode != nullptr)
                {
                    if (logActions)
                        AXLOGD("LiveEditor::Delete: '{}'", _selectedAxNode->node->getName().data());
                    deleteNode = 1;
                }
            }

            if (ImGui::MenuItem("Clone (/)"))
            {
                if (logActions)
                    AXLOGD("LiveEditor::Clone (/): '{}'",
                           _selectedAxNode && _selectedAxNode->node ? _selectedAxNode->node->getName().data() : "none");
                cloneNode = 1;
                add2Root  = true;
            }
            if (ImGui::MenuItem("Clone (.)"))
            {
                if (logActions)
                    AXLOGD("LiveEditor::Clone (.): '{}'",
                           _selectedAxNode && _selectedAxNode->node ? _selectedAxNode->node->getName().data() : "none");
                cloneNode = 2;
                add2Root  = false;
            }

            ImGui::EndPopup();
        }
        if (node)
        {
            if (node->getChildrenCount() > 0)
            {
                for (auto&& child : node->getChildren())
                {
                    if (child)
                    {
                        createXMLTree(child, ++index);
                    }
                }
            }
        }

        ImGui::TreePop();
    }
}

//// Create a JSON object
// json scene = {
//     {"setting", "Forest"},
//     {"time", "Sunrise"},
//     {"weather", "Misty"},
//     {"characters",
//      {{{"name", "Luna"},
//        {"role", "Explorer"},
//        {"description", "A curious and adventurous young woman with a knack for finding hidden paths."}},
//       {{"name", "Orion"},
//        {"role", "Guide"},
//        {"description", "A wise old ranger who knows the forest like the back of his hand."}}}},
//     {"dialogue",
//      {{{"character", "Luna"},
//        {"text", "The mist is so thick, I can barely see a thing. Are you sure we're on the right path?"}},
//       {{"character", "Orion"},
//        {"text", "Trust the forest, Luna. It has its own way of guiding those who listen."}}}},
//     {"actions",
//      {{{"character", "Luna"}, {"action", "pushes through the thick foliage, her eyes scanning the
//      surroundings."}},
//       {{"character", "Orion"}, {"action", "lights a lantern, the warm glow cutting through the mist."}}}}};

//// Print the JSON object to the console
// std::cout << scene.dump(4)
void LiveEditor::showJSONTree()
{
    // if (axNodeList.size() > 0)
    //{
    //     for (auto&& an : axNodeList)
    //     {
    //         if (an)
    //         {
    //             //          s
    //             AXLOGD("{} {}  {}", an->id, typeid(*an->node).name() + 6, an->node->getChildrenCount());
    //         }
    //     }
    //     AXLOGD("--------------------");
    // }
}

void LiveEditor::startPoint(Scene* target)
{
    //    AXLOGD("=============  {}", __FUNCTION__);
    _selectedAxNode = nullptr;

    if (target == nullptr)
    {
        close();
        return;
    }

    if (_target == target)
        return;

    _target = target;

    _director->setClearColor(Color(0, 0, 0, 0));
    _visibleSize = _director->getVisibleSize();
    _origin      = _director->getVisibleOrigin();

    ax::Vec2 size = _visibleSize / 2;
    _center       = Vec2(_origin.x + size.width / 2, _origin.y + size.height / 2);

    _drawNodeCrosshair = DrawNode::create();
    _drawNodeCrosshair->setName("LIVE::EDITOR::CROSSHAIR");
    //    _target->addChild(_drawNodeCrosshair, _target->getLocalZOrder() + 1);
    _target->addChild(_drawNodeCrosshair, 9999999);
    _drawNode = ax::DrawNode::create();
    _drawNode->setName("LIVE::EDITOR::DRAWNODE");
    _target->addChild(_drawNode, 50);
    // drawGrid();

    // axNodeList.clear();
    // scanNodeTree(_target);

    auto* presenter = ImGuiPresenter::getInstance();
    presenter->addFont(FileUtils::getInstance()->fullPathForFilename(_fontPath), _fontSize);
    presenter->enableDPIScale();
    presenter->addRenderLoop("#insp", AX_CALLBACK_0(LiveEditor::mainLoop, this), target);

    //    auto sched = _target->getScheduler();
    //    this->update
    // sched->scheduleUpdate(_target, 4, false);
}

void LiveEditor::openForCurrentScene()
{
    if (logActions)
        AXLOGD("LiveEditor::openForCurrentScene");

    startPoint(Director::getInstance()->getRunningScene());
}

void LiveEditor::close()
{
    if (logActions)
        AXLOGD("LiveEditor::close");
    _target            = nullptr;
    _drawNodeGrid      = nullptr;
    _drawNodeCrosshair = nullptr;
    _drawNode          = nullptr;

    //bezierPath.active     = false;
    //bezierPath.drawNode   = nullptr;
    //bezierPath.drawNodeCP = nullptr;
    //bezierPath.action     = nullptr;
    //bezierPath.sequence   = nullptr;
    //bezierPath.sprite     = nullptr;

    //spritePath.active     = false;
    //spritePath.drawNode   = nullptr;
    //spritePath.drawNodeCP = nullptr;
    axNodeList.clear();
    if (_selectedAxNode)
    {
        _selectedAxNode->shadow = nullptr;
        _selectedAxNode->node   = nullptr;  // peei  delete !!!
        _selectedAxNode         = nullptr;
    }

    auto presenter = ImGuiPresenter::getInstance();
    if (presenter)
    {
        presenter->removeRenderLoop("#insp");
        presenter->clearFonts();
    }
}
//
// void LiveEditor::setAutoAddToScenes(bool autoAdd)
//{
//    if (_autoAddToScenes == autoAdd)
//        return;
//
//    _autoAddToScenes = autoAdd;
//    close();
//
//    if (_autoAddToScenes)
//    {
//        openForCurrentScene();
//    }
//}

void ShowExampleAppAssetsBrowser(bool* p_open)
{
    //  IMGUI_DEMO_MARKER("Examples/Assets Browser");
    // ExampleAssetsBrowser assets_browser;
    // assets_browser.Draw("Example: Assets Browser", p_open);
}

void LiveEditor::createLiveEditorSource()
{
    //  return;
    map.clear();

    //  scanNodeTree(_target);
    resetCounters = true;
    createXMLTree(_target);
    resetCounters = false;

    //   AXLOGD("vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv");

    std::string removeSAtring = "::";
    // for (const auto& pair : map)

    enum COSF  // Create Output Source File
    {
        FUNCTION,
        PRINT,
        SETTINGS,
        PROPERTIES,
        LAST_ENTRY
    };

    std::string functions[COSF::LAST_ENTRY] = {"Func", "Print", "Settings", "Properties"};
    std::string CPP[COSF::LAST_ENTRY];
    std::string HPP[COSF::LAST_ENTRY];

    std::string sss = "_";
    for (int cosf = 0; cosf < COSF::LAST_ENTRY; cosf++)
    {
        // includes
        HPP[cosf].append(fmt::format("#pragma once eeee\n"));
        HPP[cosf].append(fmt::format("#include \"../FuncPtrsAll.h\"\n\n"));

        CPP[cosf].append(fmt::format("#include \"LiveEditor/LiveEditor.h\"\n"));
        CPP[cosf].append(fmt::format("#include \"FuncPtr{}.hpp\"\n", functions[cosf]));

        for (const auto& pair : _objects4print)
        {
            std::string funName     = pair;
            std::string toReplace   = "::";
            std::string replacement = "_";
            size_t pos              = 0;
            while ((pos = funName.find(toReplace, pos)) != std::string::npos)
            {
                funName.replace(pos, toReplace.length(), replacement);
                pos += replacement.length();  // Move past the replacement
            }


            HPP[cosf].append(fmt::format("//--- {}\n", funName));
            //         for (int i = 0; i < functions->length(); i++)

            CPP[cosf].append(fmt::format("// {} \n", pair));
            HPP[cosf].append(fmt::format("void {}{}{}(AxNode *axNode);\n", funName, sss, functions[cosf]));

            CPP[cosf].append(
                fmt::format("void ax::extension::LiveEditor::{}{}{}(AxNode *axNode)\n", funName, sss, functions[cosf]));
            CPP[cosf].append(fmt::format("{{\n"));
            if (cosf == COSF::SETTINGS)
            {
                CPP[cosf].append(fmt::format("\tstatic int iNr = 0;\n", pair, pair));
                CPP[cosf].append(fmt::format("\tif (resetCounters) iNr = 0;\n", pair, pair));
            }

            //        if (axNode->node
            //{
            //    ax::AmbientLight* obj = dynamic_cast<ax::AmbientLight*>(axNode->node);
            //    if (obj)
            //    {
            //        outHPP.append(fmt::format("ax::AmbientLight* {};\n", obj->getName().data()));
            //        outCPP.append(fmt::format("{} = ax::AmbientLight::create();\n", obj->getName().data()));
            //    }
            //    globalPrint(axNode, 1);
            //}

            CPP[cosf].append(fmt::format("\tif (axNode)\n"));
            CPP[cosf].append(fmt::format("\t{{\n"));
            CPP[cosf].append(fmt::format("\t\tif (axNode->node)\n"));
            CPP[cosf].append(fmt::format("\t\t{{\n"));
            CPP[cosf].append(fmt::format("\t\t\t{}* obj = dynamic_cast<{}*>(axNode->node);\n", pair, pair));
            CPP[cosf].append(fmt::format("\t\t\tif (obj)\n"));
            CPP[cosf].append(fmt::format("\t\t\t{{\n"));

            if (cosf == COSF::PRINT)
            {
                CPP[cosf].append(
                    fmt::format("\t\t\t\toutHPP.append(fmt::format(\"{}* {{}};\\n\", axNode->name->c_str()));\n", pair));
                CPP[cosf].append(fmt::format(
                    "\t\t\t\toutCPP.append(fmt::format(\"{{}} = {}::create();\\n\", axNode->name->c_str()));\n", pair));
            }
            if (cosf == COSF::FUNCTION)
            {
   /*             if (_objects4func)
                {*/
   
                CPP[cosf].append(fmt::format("\t\t\t\taxNode->node = {}::create();\n", pair));
            //    }
                CPP[cosf].append(fmt::format("\t\t\t\tif (axNode->node)\n", pair));
                CPP[cosf].append(fmt::format("\t\t\t\t{{\n"));
                CPP[cosf].append(fmt::format("\t\t\t\t\taxNode->axClass = new std::string(\"{}\");\n", pair));
                //  //  axNode->infoIntern = new std::string(labelOrginal->getString().data());
                CPP[cosf].append(fmt::format("\t\t\t\t\t//  axNode->infoIntern = new std::string(obj->getString());\n"));
           
                CPP[cosf].append(fmt::format("\t\t\t\t}}\n"));
                CPP[cosf].append(fmt::format("\t\t\t\telse //if (axNode->node)\n"));
                CPP[cosf].append(fmt::format("\t\t\t\t{{\n"));
                CPP[cosf].append(fmt::format("\t\t\t\t}}\n"));
            }
            if (cosf == COSF::SETTINGS)
            {
                CPP[cosf].append(fmt::format("\t\t\t\tstd::string name = axNode->node->getName().data();\n"));
                CPP[cosf].append(fmt::format("\t\t\t\tif (name.length() == 0)\n"));
                CPP[cosf].append(fmt::format("\t\t\t\t{{\n"));
                CPP[cosf].append(
                    fmt::format("\t\t\t\t\tstd::string newName = generateName(axNode->axClass->data());\n"));
                CPP[cosf].append(fmt::format("\t\t\t\t\tnewName.append(std::to_string(iNr++));\n"));
                CPP[cosf].append(fmt::format("\t\t\t\t\taxNode->name = &newName;\n"));
                CPP[cosf].append(fmt::format("\t\t\t\t\taxNode->node->setName(newName.data());\n"));
                CPP[cosf].append(fmt::format("\t\t\t\t\t//  axNode->infoIntern = new std::string(obj->getString());\n"));
                CPP[cosf].append(fmt::format("\t\t\t\t}}\n"));
            }

            CPP[cosf].append(fmt::format("\t\t\t}}\n"));
            CPP[cosf].append(fmt::format("\t\t\telse //if (obj)\n"));
            CPP[cosf].append(fmt::format("\t\t\t{{\n"));
            CPP[cosf].append(fmt::format("\t\t\t}}\n"));

            // callbacks?
            auto result = _objects4callback.find(pair);
            if (result != _objects4callback.end())
            {
                // CPP[cosf].append(fmt::format("\t\t\tauto result = _objects4callback.find(\"{}\");\n", pair));
                // CPP[cosf].append(fmt::format("\t\t\tif (result != _objects4callback.end())\n"));
                // CPP[cosf].append(fmt::format("\t\t\t{{\n"));

                CPP[cosf].append(fmt::format(
                    "\t\t\tax::extension::LiveEditor::callbackStruct callback;  // = new callbackStruct()\n"));
                CPP[cosf].append(fmt::format("\t\t\tcallback.klass    = axNode->parent->getName();\n"));
                CPP[cosf].append(fmt::format("\t\t\tcallback.function = axNode->node->getName();\n"));
                CPP[cosf].append(fmt::format("\t\t\tcallback.function.append(\"Callback\");\n"));
                CPP[cosf].append(fmt::format("\t\t\tcallback.dhis = \"this\";\n"));
                CPP[cosf].append(fmt::format("\t\t\tfunctionCalls.emplace_back(callback);\n"));
                //         CPP[cosf].append(fmt::format("\t\t\t}} //if (result != _objects4callback.end())\n"));
            }
            // close brackets
            CPP[cosf].append(fmt::format("\t\t}}\n"));
            CPP[cosf].append(fmt::format("\t}}\n"));
            CPP[cosf].append(fmt::format("}}\n"));
            CPP[cosf].append(fmt::format("\n"));
        }
        HPP[cosf].append(fmt::format("//---\n"));

        HPP[cosf].append(fmt::format("\n"));
        HPP[cosf].append(fmt::format("\n"));

        // std::vector<std::string> ase_objFunc = {
        //     "ax::Label",}
        // outLiveEditorStringHPP.append(fmt::format("std::vector<std::string> ase_objFunc = {{\n"));
        // for (const auto& pair : map)
        //{
        //    outLiveEditorStringHPP.append(fmt::format("\"{}\"\n", pair.first));
        //}
        // outLiveEditorStringHPP.append(fmt::format("}},\n"));
        ////   AXLOGD("^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^");

        //    std::string axObject;
        // std::string axObjectFunc;
        // std::string axObjectPrint;

        HPP[cosf].append(fmt::format("\n"));
        HPP[cosf].append(fmt::format("\n"));
        HPP[cosf].append(fmt::format("\n"));

        // std::string axObjectFunction[4];
        // for (auto&& item : _objects)
        //{
        //     std::string axFunc      = item;
        //     std::string toReplace   = "::";
        //     std::string replacement = "_";
        //     size_t pos              = 0;
        //     while ((pos = axFunc.find(toReplace, pos)) != std::string::npos)
        //     {
        //         axFunc.replace(pos, toReplace.length(), replacement);
        //         pos += replacement.length();  // Move past the replacement
        //     }
        //     //   {& ax::extension::LiveEditor::ax_Label}

        //    for (int i = 0; i < functions->length(); i++)
        //    {
        //        axObjectFunction[i] = "&ax::extension::LiveEditor::";
        //        axObjectFunction[i].append(axFunc);
        //        axObjectFunction[i].append(functions[i]);
        //    }

        //    // std::string axObjectFunc = "&ax::extension::LiveEditor::";
        //    // axObjectFunc.append(axFunc);
        //    // axObjectFunc.append("Func");

        //    // std::string axObjectPrint = "&ax::extension::LiveEditor::";
        //    // axObjectPrint.append(axFunc);
        //    // axObjectPrint.append("Print");

        //    // std::string axObjectProperty = "&ax::extension::LiveEditor::";
        //    // axObjectProperty.append(axFunc);
        //    // axObjectProperty.append("Properties");

        //    // std::string axObjectSettings = "&ax::extension::LiveEditor::";
        //    // axObjectSettings.append(axFunc);
        //    // axObjectSettings.append("Settings");

        //    //    {"ax::label", {&ax::extension::LiveEditor::ax_Label, &ax::extension::LiveEditor::ax_Label}},

        //    HPP[cosf].append(fmt::format("{{\"{}\", {{{}, {}, {}, {}}}}},\n", item.data(), axObjectFunction[0].data(),
        //                                 axObjectFunction[1].data(), axObjectFunction[2].data(),
        //                                 axObjectFunction[3].data()));

        //    HPP[cosf].append(fmt::format("\n"));
        //    HPP[cosf].append(fmt::format("\n"));
        //    HPP[cosf].append(fmt::format("\n"));

        //    HPP[cosf].append(
        //        fmt::format("extern std::function<ax::Node*(ax::extension::LiveEditor&, ax::Node*)> funcPtr[] =
        //        {{\n"));
        //}
        //
        // extern std::function<ax::Node*(ax::extension::LiveEditor&, ax::Node*)> funcPtr[] = {
        //    {&ax::extension::LiveEditor::ax_Label},
        // for (auto&& item : _objects)
        //{
        //    std::string axFunc      = item;
        //    std::string toReplace   = "::";
        //    std::string replacement = "_";
        //    size_t pos              = 0;
        //    while ((pos = axFunc.find(toReplace, pos)) != std::string::npos)
        //    {
        //        axFunc.replace(pos, toReplace.length(), replacement);
        //        pos += replacement.length();  // Move past the replacement
        //    }
        //    //   {& ax::extension::LiveEditor::ax_Label}
        //    std::string axObjectFunc = "&ax::extension::LiveEditor::";
        //    axObjectFunc.append(axFunc);
        //    axObjectFunc.append("Func");

        //    std::string axObjectPrint = "&ax::extension::LiveEditor::";
        //    axObjectPrint.append(axFunc);
        //    axObjectPrint.append("Print");

        //    std::string axObjectSettings = "&ax::extension::LiveEditor::";
        //    axObjectSettings.append(axFunc);
        //    axObjectSettings.append("Property");

        //    std::string axObjectProperties = "&ax::extension::LiveEditor::";
        //    axObjectProperties.append(axFunc);
        //    axObjectProperties.append("Property");

        //    //    {"ax::label", {&ax::extension::LiveEditor::ax_Label, &ax::extension::LiveEditor::ax_Label}},
        //    HPP[cosf].append(fmt::format("{{{}}},\n", axObjectFunc.data()));
        //}

        //
        // -----  create source file
        //
        //D:\_git\axmol\extensions\LiveEditor\src\LiveEditor\LiveEditor\generated
        for (int i = 0; i < COSF::LAST_ENTRY; i++)
        {
            // hpp
            std::string hppFileName = "D:/_git/axmol/extensions/LiveEditor/src/LiveEditor/LiveEditor/generated/FuncPtr";
            hppFileName.append(functions[i]);
            hppFileName.append(".hpp");
            std::ofstream outFileHPP(hppFileName);
            if (outFileHPP.is_open())
            {
                // Write data to the file
                outFileHPP << HPP[i];
                // Close the file
                outFileHPP.close();
            }
            else
            {
                std::cerr << "Error: Unable to open file for writing." << std::endl;
            }
            // cpp
         //   std::string cppFileName = "FuncPtr";
            std::string cppFileName = "D:/_git/axmol/extensions/LiveEditor/src/LiveEditor/LiveEditor/generated/FuncPtr";
            cppFileName.append(functions[i]);
            cppFileName.append(".cpp");
            std::ofstream outFileCPP(cppFileName);
            if (outFileCPP.is_open())
            {
                // Write data to the file
                outFileCPP << CPP[i];
                // Close the file
                outFileCPP.close();
                //   std::cout << "File saved successfully!" << std::endl;
            }
            else
            {
                std::cerr << "Error: Unable to open file for writing." << std::endl;
            }
        }
    }
}

void LiveEditor::createSourceFromAxmolObject()
{
    for (auto axNode : axNodeList)
    {
        // Already emitted inline by its parent's own Print function (e.g. a Menu's items), so
        // printing it again here would duplicate its create()/declaration.
        if (axNode->printedToSource)
            continue;

        std::string axClass = axNode->axClass->data();
        AXLOGD("Searching..... {}", axClass.data());
        for (auto&& item : _objects4print)  // <<<<<<<<<<<<<<<<<<  vollstaendige liste!!!
        {
            // Only print the function entry matching this node's actual class, not every known
            // class: calling axObjectPrint for every type here emitted one member declaration per
            // known ax:: type for every single node.
            if (item == axClass)
            {
                auto result = functionMap.find(item);
                if (result != functionMap.end())
                {
                    AXLOGD("fouddd..... {}", item);
                    functionMap[item].axObjectPrint(*this, axNode);
                }
                else
                {
                    AXLOGD("Not Supported Object: {}", item.data());
                    // std::string scene = "";
                    // scene.append(typeID.c_str());
                    // axNode->node->setName(scene);
                }
            }
        }
    }

    outCPP.append(fmt::format("\n// AX_CALLBACKs\n"));
    for (auto&& callback : functionCalls)
    {
        outPHPP.append(fmt::format("void {}(ax::Object* sender);\n", callback.function.data()));
        outCPP.append(fmt::format("void <scene>::{}(ax::Object * sender)\n", callback.function.data()));
        outCPP.append(fmt::format("{{\n"));
        outCPP.append(fmt::format("\tAXLOGD(\"{}\");\n", callback.function.data()));
        outCPP.append(fmt::format("}}\n"));
    }

    // Create an output file stream object
    std::ofstream outFileCPP("LiveEditorCPP.txt");

    // Check if the file is open
    if (outFileCPP.is_open())
    {
        // Write data to the file
        outFileCPP << outCPP;

        // Close the file
        outFileCPP.close();
        //   std::cout << "File saved successfully!" << std::endl;
    }
    else
    {
        std::cerr << "Error: Unable to open file for writing." << std::endl;
    }

    std::ofstream outFileHPP("LiveEditorHPP.txt");



    // Check if the file is open
    if (outFileHPP.is_open())
    {

        outFileHPP << outPHPP;

        outFileHPP << outHPP;

        // Close the file
        outFileHPP.close();
        //   std::cout << "File saved successfully!" << std::endl;
    }
    else
    {
        std::cerr << "Error: Unable to open file for writing." << std::endl;
    }

    // Also write a fixed-location copy, so the export is always findable in one place
    // regardless of the running exe's current working directory (which varies by build
    // config/launch method).
    const char* exportDir = "D:/_git/_myAmolHubs/externals/axmol3/tests/cpp-tests/Source/LiveEditorExport/";

    std::ofstream outFileCPPFixed(std::string(exportDir) + "LiveEditorCPP.txt");
    if (outFileCPPFixed.is_open())
    {
        outFileCPPFixed << outCPP;
        outFileCPPFixed.close();
    }

    std::ofstream outFileHPPFixed(std::string(exportDir) + "LiveEditorHPP.txt");
    if (outFileHPPFixed.is_open())
    {
        outFileHPPFixed << outPHPP;
        outFileHPPFixed << outHPP;
        outFileHPPFixed.close();
    }

    // AXLOGD("vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv");

    // for (const auto& pair : map)
    //{
    //     AXLOGD("{} {}", pair.first, pair.second);  // std::cout << pair.first << ": " << pair.second <<
    //     std::endl;
    // }

    // AXLOGD("^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^");

    ////   return;

    // AXLOGD("#include \"MainScene.h\"");

    // AXLOGD("void MainScene::initScene()");
    // AXLOGD("{{");
}

void LiveEditor::createSource()
{

    // return;

    // AXLOGD("#include \"MainScene.h\"");

    // AXLOGD("void MainScene::initScene()");
    // AXLOGD("{{");

    // createLiveEditorSource() is the original author's own dev-time code generator: it regenerates
    // LiveEditor's internal FuncPtr*.hpp/.cpp dispatch stubs into a hardcoded path under the upstream
    // "generated" folder, which this port excludes (dead/duplicate code). Not relevant to exporting a
    // scene to C++, so it's not called here.
    createSourceFromAxmolObject();

    return;
    // if (node->node)
    //{
    //     if (dynamic_cast<ax::Label*>(node->node) || dynamic_cast<ax::Sprite*>(node->node) ||
    //         dynamic_cast<ax::MenuItemImage*>(node->node))
    //     {

    //        std::string typid = typeid(*node->node).name() + 6;
    //        auto parent       = node->node->getParent();
    //        if (parent)
    //        {
    //            /*                  auto menu = dynamic_cast<ax::Menu*>(node->node);
    //                              if (menu)
    //                              {
    //                                  ax_MenuPrint(menu);

    //                                  AXLOGD("    {}->setPosition(Vec2({},{}));", typid,
    //               node->node->getPosition().x, node->node->getPosition().y); AXLOGD("    this->addChild({},{});",
    //               typid, node->node->getLocalZOrder()); continue;
    //                              }*/
    //            std::string parentid = typeid(*parent).name() + 6;
    //            if (parentid.find("Menu") == std::string::npos)
    //            {

    //                AXLOGD("// ");
    //                AXLOGD("// ADD Labels");
    //                AXLOGD("// ");

    //                auto label = dynamic_cast<ax::Label*>(node->node);
    //                ax_LabelPrint(label);
    //                AXLOGD("    {}->setPosition(Vec2({}, {}));", typid, node->node->getPosition().x,
    //                       node->node->getPosition().y);
    //                AXLOGD("    this->addChild({}, {});", typid, node->node->getLocalZOrder());
    //                continue;

    //                AXLOGD("// ");
    //                AXLOGD("// ADD Sprites");
    //                AXLOGD("// ");

    //                auto sprite = dynamic_cast<ax::Sprite*>(node->node);
    //                ax_SpritePrint(sprite);

    //                AXLOGD("    {}->setPosition(Vec2({}, {}));", typid, node->node->getPosition().x,
    //                       node->node->getPosition().y);
    //                AXLOGD("    this->addChild({}, {});", typid, node->node->getLocalZOrder());
    //                continue;
    //            }

    //            auto menuItemImage = dynamic_cast<ax::MenuItemImage*>(node->node);
    //            if (menuItemImage)
    //            {
    //                AXLOGD("// ");
    //                AXLOGD("// ADD MenuItemImage");
    //                AXLOGD("// ");

    //                std::string typid = typeid(*node->node).name() + 6;
    //                // auto menuItemImage = dynamic_cast<ax::MenuItemImage*>(node->node);
    //                ax_MenuItemImagePrint(menuItemImage);

    //                AXLOGD("    {}->setPosition(Vec2({}, {}));", typid, node->node->getPosition().x,
    //                       node->node->getPosition().y);
    //                AXLOGD("    this->addChild({}, {});", typid, node->node->getLocalZOrder());

    //                auto parent = node->node->getParent();
    //                if (parent)
    //                {
    //                    AXLOGD("// ");
    //                    AXLOGD("// ADD Menu");
    //                    AXLOGD("// ");

    //                    auto menu = dynamic_cast<ax::Menu*>(node->node);
    //                    ax_MenuPrint(menu);

    //                    std::string typid = typeid(menu).name() + 6;
    //                    AXLOGD("    {}->setPosition(Vec2({}, {}));", typid, menu->getPosition().x,
    //                           node->node->getPosition().y);
    //                    AXLOGD("    this->addChild({}, {});", typid, menu->getLocalZOrder());
    //                }
    //                continue;
    //            }

    //            auto menuItemLabel = dynamic_cast<ax::MenuItemLabel*>(node->node);
    //            if (menuItemLabel)
    //            {
    //                std::string typid = typeid(menuItemLabel).name() + 6;

    //                ax_MenuItemLabelPrint(menuItemLabel);

    //                AXLOGD("    {}->setPosition(Vec2({}, {}));", typid, menuItemLabel->getPosition().x,
    //                       node->node->getPosition().y);
    //                AXLOGD("    this->addChild({}, {});", typid, menuItemLabel->getLocalZOrder());

    //                auto parent = menuItemLabel->getParent();
    //                if (parent)
    //                {
    //                    AXLOGD("// ");
    //                    AXLOGD("// ADD Menu");
    //                    AXLOGD("// ");

    //                    auto menu = dynamic_cast<ax::Menu*>(node->node);
    //                    ax_MenuPrint(menu);

    //                    AXLOGD("    {}->setPosition(Vec2({}, {}));", typid, node->node->getPosition().x,
    //                           node->node->getPosition().y);
    //                    AXLOGD("    this->addChild({}, {});", typid, node->node->getLocalZOrder());
    //                }
    //                continue;
    //            }
    //        }
    //    }
    //}
}

//
// Combo with std::vector<std::string>
//
static bool ImGuiComboUI(const std::string& caption, std::string& current_item, const std::vector<std::string>& items)
{
    bool changed = false;

    if (ImGui::BeginCombo(caption.c_str(), current_item.c_str()))
    {
        for (int n = 0; n < items.size(); n++)
        {
            bool is_selected = (current_item == items[n]);
            if (ImGui::Selectable(items[n].c_str(), is_selected))
            {
                current_item = items[n];
                changed      = true;
            }
            if (is_selected)
            {
                // Set the initial focus when opening the combo (scrolling + for
                // keyboard navigation support in the upcoming navigation branch)
                ImGui::SetItemDefaultFocus();
            }
        }
        ImGui::EndCombo();
    }

    return changed;
}

// Get current date/time, format is YYYY-MM-DD.HH:mm:ss
const std::string currentDateTime()
{
    time_t now = time(0);
    struct tm tstruct;
    char buf[80];
    tstruct = *localtime(&now);
    // Visit http://en.cppreference.com/w/cpp/chrono/c/strftime
    // for more information about date/time format
    strftime(buf, sizeof(buf), "%Y-%m-%d.%X", &tstruct);

    return buf;
}

void LiveEditor::mainLoop()
{
    if (!selectedFileProperty.empty())
    {
        currentLEDir = currentDir.string();
        currentLEDir.append("/");
        currentLEDir.append(selectedFileProperty);
    }

    bool scan = false;
    if (!_target)
    {
        close();
        return;
    }

    // ImGUI stuff
    static bool window = true;

    ImGui::SetNextItemOpen(true, ImGuiCond_Once);

    std::string version = fmt::format("Live::Editor {} (Axmol {})", versionLiveEditor.data(), axmolVersion());
    ImGui::Begin(version.c_str(), &window, ImGuiWindowFlags_AlwaysAutoResize);

    ImGui::SetNextItemOpen(true, ImGuiCond_Once);
    if (ImGui::TreeNodeEx("::Map"))
    {
        static bool r14 = true;
        ImGui::RadioButton("Orthogonal", r14);

        /*                   ImGui::SameLine();
                           static bool r15 = false;
                           ImGui::RadioButton("Isometric", r15);

                           ImGui::SameLine();
                           static bool r16 = false;
                           ImGui::RadioButton("Hexagonal", r16);

                           ImGui::SameLine();
                           static bool r17 = false;
                           ImGui::RadioButton("Triagonal", r17);*/

        //  ImGui::PushID(_id++);
        ImGui::Checkbox("Visible", &grid.visible);
        //    ImGui::PopID();

        ImGui::SameLine();
        ImGui::PushID("gridSnap");
        ImGui::Checkbox("Snap", &grid.snap);
        ImGui::PopID();
        // ImGui::SameLine();
        // ImGui::Checkbox("Flip", &grid.flip);

        ImGui::SameLine();
        ImGui::Checkbox("Show crosshair", &grid.cross);
        if (!grid.cross)
            _drawNodeCrosshair->clear();
        else if (_selectedAxNode)
        {
            if (_selectedAxNode->node)
            {
                //              drawCrossAir(_selectedAxNode->node->getPosition());
            }
        }
        ImGui::SameLine();
        ImGui::PushItemWidth(50);
        ImGui::InputFloat("Global Z", &grid.globalZOrder);
        ImGui::PopItemWidth();
        static float col22[4] = {1.0f, 0.0f, 0.2f, 0.5f};
        ImGui::ColorEdit4("Grid color", col22);
        grid.color = ax::Color(col22[0], col22[1], col22[2], col22[3]);
        //      ImGui::PopItemWidth();

        static bool snapGridSize = false;
        ImGui::PushID("gridSnapS");
        ImGui::Checkbox("Snap", &snapGridSize);
        ImGui::PopID();
        ImGui::SameLine();
        auto s         = grid.size;
        float _size[2] = {s.x, s.y};
        ImGui::DragFloat2("Size", _size);
        grid.size = {_size[0], _size[1]};
        if (grid.size.x < 2)
            grid.size.x = 2;
        if (grid.size.y < 2)
            grid.size.y = 2;

        if (snapGridSize)
        {
            grid.size.y = grid.size.x;
        }

        static bool snapStartPos = false;
        ImGui::PushID("gridSnapSt");
        ImGui::Checkbox("Snap", &snapStartPos);
        ImGui::PopID();

        ImGui::SameLine();
        auto pos      = grid.start;
        float _pos[2] = {pos.x, pos.y};
        ImGui::DragFloat2("Start Pos", _pos);
        grid.start = {_pos[0], _pos[1]};
        if (snapStartPos)
        {
            grid.start.y = grid.start.x;
        }
        ImGui::PushItemWidth(50);
        ImGui::InputFloat("Scale Step", &scaleStep);
        ImGui::SameLine();
        ImGui::InputFloat("Rotation Step", &rotationStep);
        ImGui::PopItemWidth();
        ImGui::SameLine();
        static bool debugView = false;
        ImGui::Checkbox("Debug View", &debugView);
        debugViewLE = debugView;
        debugViewer();
        //// ImGui::PopItemWidth();
        ImGui::TreePop();
    }

    // if (ImGui::Button("::Objects"))
    //     ImGui::OpenPopup("::Add Objects");

    // ImGui::SameLine();

    // ImGui::Checkbox("Root", &add2Root);

    // if (ImGui::BeginPopupModal("::Add Objects", NULL, ImGuiWindowFlags_AlwaysAutoResize))
    //{
    //     ImGui::Text("This is a modal popup.");

    //    const char* items[axmolObjectsSize];
    //    static int item_current = 0;
    //    for (int i = 0; i < ase_objFunc.size(); i++)
    //    {
    //        items[i]        = ase_objFunc[i].c_str();
    //        axmolObjects[i] = false;
    //    }
    //    ImGui::Combo("##", &item_current, items, ase_objFunc.size());
    //    if (ImGui::Button("Close"))
    //        ImGui::CloseCurrentPopup();
    //    ImGui::EndPopup();
    //}

    if (ImGui::TreeNodeEx("::Objects"))
    {

        //         "ax::Menu", "ax::MenuItemFont", "ax::MenuItemImage", "ax::MenuItemLabel", "ax::MenuItemSprite",

        const char* items[axmolObjectsSize];
        static int item_current = 0;
        int i                   = 0;

        for (auto&& item : _objects)
        {
            // if (add2Root && item.contains("ax::MenuItem"))
            //{
            //     continue;
            // }
            items[i++] = item.c_str();
        }
        ImGui::Combo("##", &item_current, items, i);
        ImGui::SameLine();
        axmolObjects[item_current] = true;

        if (ImGui::Button("::Create"))
        {
            if (logActions)
                AXLOGD("LiveEditor::Create: '{}'", items[item_current]);
            AxNode* axNode     = new AxNode;
            //  axNode->infoIntern = new std::string("");

            auto result = functionMap.find(items[item_current]);
            if (result != functionMap.end())
            {
                functionMap[items[item_current]].axObjectFunc(*this, axNode);
                axNode->axClass = new std::string(items[item_current]);
            }
            else
            {
                AXLOGD("Not Supported Object: {} in =>  {}", items[item_current], __FUNCTION__);
                // std::string scene = "";
                // scene.append(typeID.c_str());
                // axNode->node->setName(scene);
            }

            if (!axNode->node)
            {
                AXLOGD("ERROR creating new object");
                //        return nullptr;
            }
            // Vec2 parentPos = _target->getPosition();
            // if (_selectedAxNode && _selectedAxNode->node)
            //{
            //     auto parent = _selectedAxNode->node->getParent();
            //     if (parent)
            //     {
            //         parentPos = parent->getPosition();
            //     }
            // }

            // axNode->shadow = new ax::Node;
            // axNode->shadow->setColor(axNode->node->getColor());
            // axNode->shadow->setLocalZOrder(axNode->node->getLocalZOrder());
            // axNode->shadow->setGlobalZOrder(axNode->node->getGlobalZOrder());
            // axNode->shadow->setPosition(-2000, -2000);
            // axNode->shadow->setVisible(false);

            if (add2Root || !_selectedAxNode)
            {
                posCrosshair = Vec2(200 + AXRANDOM_MINUS1_1() * 20, 200 + AXRANDOM_MINUS1_1() * 20);
                axNode->node->setPosition(posCrosshair);

                _target->addChild(axNode->node);
                ui::Helper::centerNode(axNode->node);
                axNode->parent = _target;
            }
            else
            {
                posCrosshair = Vec2(AXRANDOM_MINUS1_1() * 20, AXRANDOM_MINUS1_1() * 20);
                axNode->node->setPosition(posCrosshair);
                // A freshly created node's shadow stays null until the next scene-tree rescan
                // sets it up (see AxNode's default constructor), so it must be null-checked here.
                if (axNode->shadow)
                    axNode->shadow->setPosition(axNode->node->getPosition());
                _selectedAxNode->node->addChild(axNode->node);
                //      _selectedAxNode->shadow->addChild(axNode->node);
                axNode->parent = _selectedAxNode->node;
                ui::Helper::centerNode(axNode->node);
            }
            _selectedAxNode = axNode;
            drawCrossAir();
        }

        ImGui::SameLine();

        ImGui::Checkbox("Root", &add2Root);
        ImGui::TreePop();
    }
    if (ImGui::TreeNodeEx("::Export"))
    {
        // ImGui::Button("::Scan");
        //// ImGui::SameLine();
        //// drawPropertyTree();
        ///*           ImGui::SameLine();
        //           if (ImGui::Button("::scene::show"))
        //           {
        //           }*/

        ////// ImGui::SameLine();
        //// if (ImGui::Button("::create::source"))
        ////{
        ////     createSource();
        //// }
        ////                     if (ImGui::Button("::Live::Load"))
        //{
        //    serializeNodeTree();
        //    //  createSource();
        //}

        // if (ImGui::Button("::Load"))
        //{
        //     loadFile();
        // }
        // ImGui::SameLine();
        // if (ImGui::Button("::Save"))
        //{
        //     saveFile();
        //     //  serializeNodeTree();
        //     //  createSource();
        // }
        // if (ImGui::Button("::Load::Json"))
        //{
        //     serializeNodeTree();
        //     //  createSource();
        //
        // ImGui::SameLine();
        // if (ImGui::Button("::Save::Json"))
        //{
        //     serializeNodeTree();
        //     //  createSource();
        // }
        ImGui::Checkbox("Initial", &saveInitial);
        ImGui::SameLine();
        if (ImGui::Button("::Save::C++"))
        {
            if (logActions)
                AXLOGD("LiveEditor::Save::C++ (initial={})", saveInitial);
            axmolCPPVersion       = true;
            std::string copyright = fmt::format(
                "//\n// This file is generated by Live::Editor {} {} (Axmol {}), All rights reserved.\n//\n",
                versionLiveEditor.data(), currentDateTime().c_str(), axmolVersion());
            outCPP  = copyright;
            outPHPP = copyright;
            outPHPP.append("...\n");

            outHPP.append("\nprivate:\n");
            outHPP.append("...\n");

            if (screenMiddle)
            {
                outHPP.append("ax::Vec2 center;\n\n");

                outCPP.append("...\n");
                outCPP.append("if (!Scene::init())\n");
                outCPP.append("{\n");
                outCPP.append("return false;\n");
                outCPP.append("}\n");
                outCPP.append("...\n");
                outCPP.append(
                    "center = ax::Vec2(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y);\n\n");
            }

            serializeNodeTree();
            createSource();
        }
        ImGui::SameLine();

        bool disabledAxmolTest = true;
        if (disabledAxmolTest)
        {
            ImGui::BeginDisabled();
        }
        if (ImGui::Button("::Save::C++ (Axmol Test)"))
        {
        }
        if (disabledAxmolTest)
        {
            ImGui::EndDisabled();
        }
        ImGui::SameLine();
        bool disabledAxmol2 = true;
        if (disabledAxmol2)
        {
            ImGui::BeginDisabled();
        }
        if (ImGui::Button("::Save::C++ (Axmol 2.x)"))
        {
            axmolCPPVersion = false;
        }
        if (disabledAxmol2)
        {
            ImGui::EndDisabled();
        }

        // if (ImGui::Button("::Debug"))
        //{
        //     serializeNodeTree();
        //     //  createSource();
        // }
        ImGui::TreePop();
    }

    ImGui::End();

    ShowTreeWindow();

    //  ShowObjectsWindow();

    drawGrid();

    if (showAssets)
    {
        extensions.emplace_back(".png");
        //   extensions.emplace_back(".jpg");
        ShowAssetsWindow();
    }

    scanNodeTree(_target);
}

ax::Node* LiveEditor::createClone()
{
    return nullptr;
    ax::Node* axObject = nullptr;
    std::string type;
    std::string* axClass = _selectedAxNode->axClass;
    auto orginalNode     = _selectedAxNode->node;
    bool visible         = false;

    {  // Different ax::Object behavior  // better make an own methode e.g: /// visible = findAxObject(node,
       // typeID); //

        if (*axClass == "ax::Camera")
        {
            auto axObject = (ax::Camera*)orginalNode;
            visible       = axObject->isVisible();
        }
        if (*axClass == "ax::Menu")
        {
            auto axObject = (ax::Menu*)orginalNode;
            visible       = axObject->isVisible();
        }
        if (*axClass == "ax::MenuItemLabel")
        {
            auto axObject = (ax::MenuItemLabel*)orginalNode;
            visible       = axObject->isVisible();
        }
        if (*axClass == "ax::MenuItemImage")
        {
            auto axObject = (ax::MenuItemImage*)orginalNode;
            visible       = axObject->isVisible();
        }
        if (*axClass == "ax::Label")
        {
            auto orginalNode    = (ax::Label*)_selectedAxNode->node;
            ax::Label* axObject = nullptr;

            switch (orginalNode->getLabelType())
            {
            case ax::Label::LabelType::TTF:
            {
                auto orginalConfig = orginalNode->getTTFConfig();

                TTFConfig ttfConfig(orginalConfig.fontFilePath, orginalConfig.fontSize, GlyphCollection::DYNAMIC,
                                    nullptr, true);
                ttfConfig.distanceFieldEnabled = false;

                axObject = Label::createWithTTF(ttfConfig, orginalNode->getString());

                break;
            }
            case ax::Label::LabelType::BMFONT:
            {

                break;
            }
            case ax::Label::LabelType::CHARMAP:
            {

                break;
            }
            case ax::Label::LabelType::STRING_TEXTURE:
            {

                break;
            }
            default:
                break;
            }

            // axObject->setTextColor(orginalNode->getTextColor());

            // switch (orginalNode->getLabelEffectType())
            //{
            // case LabelEffect::UNDERLINE:
            //     axObject->enableUnderline();
            //     break;
            // case LabelEffect::STRIKETHROUGH:
            //     axObject->enableStrikethrough();
            //     break;
            // case LabelEffect::GLOW:
            //     axObject->enableGlow(Color32::yellow);
            //     break;
            // case LabelEffect::OUTLINE:
            //     break;
            // case LabelEffect::BOLD:
            //     axObject->enableBold();
            //     break;
            // case LabelEffect::ITALICS:
            //     axObject->enableItalics();
            //     break;
            // case LabelEffect::SHADOW:
            //     axObject->enableShadow();
            //     break;
            // case LabelEffect::NORMAL:
            //     break;
            // default:
            //     break;
            // }

            return axObject;
        }
        if (*axClass == "ax::ui::Text")
        {
            auto axObject = (ax::ui::Text*)orginalNode;
            type.append(" \"");
            type.append(axObject->getString().data());
            type.append("\"");
            visible = axObject->isVisible();
        }
        if (*axClass == "ax::ui::Button")
        {
            auto axObject = (ax::ui::Button*)orginalNode;
            type.append(" \"");
            type.append(axObject->getTitleText().data());
            type.append("\"");
            visible = axObject->isVisible();
        }
        if (*axClass == "ax::Sprite")
        {
            auto axObject    = (ax::Sprite*)orginalNode;
            auto texture     = axObject->getTexture();
            std::string path = texture->getPath();

            int f = path.find("/Content/");
            if (f >= 0)
            {
                type.append(" \"");
                std::filesystem::path file = std::filesystem::path(path).filename();
                type.append(file.string());
                type.append("\"");
            }

            visible = axObject->isVisible();
        }
        if (*axClass == "ax::ui::RichText")
        {
            auto axObject = (ax::ui::RichText*)orginalNode;
            ax::ui::RichElementText richElementText;
            type.append(" \"");
            std::string _text = axObject->getName().data();
            type.append("\"");
            // axObject->formatText();

            type.append(_text);
            visible = axObject->isVisible();
        }
        //if (*axClass == "spine::SkeletonAnimation")
        //{
        //    spineSkeletonAnimation = (spine::SkeletonAnimation*)orginalNode;
        //    anim                   = spineSkeletonAnimation->getSkeleton()->getData()->getAnimations();

        //    // std::string str = std::format("{}_{}", "ax::Label", nr);

        //    auto node = spineSkeletonAnimation->getChildByName("LIVE::EDITOR::LABEL");
        //    if (!node)
        //    {
        //        auto LiveEditorLabel = Label::createWithTTF("", "fonts/Marker Felt.ttf", 20);
        //        spineSkeletonAnimation->addChild(LiveEditorLabel);
        //        LiveEditorLabel->setName("LIVE::EDITOR::LABEL");
        //    }

        //    // auto LiveEditorLabel = Label::createWithTTF("", "fonts/Marker Felt.ttf", 10);
        //    // spineSkeletonAnimation->addChild(LiveEditorLabel);
        //    // LiveEditorLabel->setName("LABEL");
        //    //  for (int i = 0; i < anim.size(); i++)
        //    //{
        //    //      spine::String a = anim[i]->getName();
        //    //      AXLOGD("{}", a.buffer());
        //    visible = spineSkeletonAnimation->isVisible();
        //}
    }

    return axObject;
}

void LiveEditor::ShowSourceWindow()
{
    {
        bool keep_open = true;
        ImGui::Begin("::Export", &keep_open, ImGuiWindowFlags_AlwaysAutoResize);
        // ImGui::Button("::Scan");
        //// ImGui::SameLine();
        //// drawPropertyTree();
        ///*           ImGui::SameLine();
        //           if (ImGui::Button("::scene::show"))
        //           {
        //           }*/

        ////// ImGui::SameLine();
        //// if (ImGui::Button("::create::source"))
        ////{
        ////     createSource();
        //// }
        ////                     if (ImGui::Button("::Live::Load"))
        //{
        //    serializeNodeTree();
        //    //  createSource();
        //}

        // if (ImGui::Button("::Load"))
        //{
        //     loadFile();
        // }
        // ImGui::SameLine();
        // if (ImGui::Button("::Save"))
        //{
        //     saveFile();
        //     //  serializeNodeTree();
        //     //  createSource();
        // }
        // if (ImGui::Button("::Load::Json"))
        //{
        //     serializeNodeTree();
        //     //  createSource();
        // }
        // ImGui::SameLine();
        // if (ImGui::Button("::Save::Json"))
        //{
        //     serializeNodeTree();
        //     //  createSource();
        // }
        ImGui::Checkbox("Initial", &saveInitial);
        ImGui::SameLine();
        if (ImGui::Button("::Save::C++"))
        {
            if (logActions)
                AXLOGD("LiveEditor::ShowSourceWindow::Save::C++ (initial={})", saveInitial);
            serializeNodeTree();
            createSource();
        }
        // if (ImGui::Button("::Debug"))
        //{
        //     serializeNodeTree();
        //     //  createSource();
        // }
        ImGui::End();
    }
}

void LiveEditor::ShowAssetsWindow()
{
    static bool isActiv = true;
    Init();
    Render();
    return;

    // std::string path = "";
    // if (0)
    //{

    //    bool keep_open = true;
    //    //   ImGui::SetNextItemOpen(true, ImGuiCond_Once);

    //    ImGui::Begin("::Assets", &keep_open, ImGuiWindowFlags_AlwaysAutoResize);
    //    static bool showPlists = true;
    //    ImGui::Checkbox("Show Plists", &showPlists);
    //    ImGui::SameLine();
    //    static bool showSprites = true;
    //    ImGui::Checkbox("Show Sprites", &showSprites);
    //    // Directory path to read
    //    std::string directoryPath = "_LiveEditor";

    //    // Vector to store the list of files
    //    std::vector<std::string> fileList;

    //    // Read the directory recursively
    //    readDirectoryRecursive(directoryPath, fileList);

    //    // Print the list of files
    //    int x = 0;

    //    for (const auto& file : fileList)
    //    {
    //        AXLOGD("{}", file.c_str());

    //        if (file.contains(".plist") && showPlists)
    //        {
    //            bool addToApp     = false;
    //            std::string plist = file.substr(file.find_last_of('/') + 1);
    //            std::string id    = "##" + plist;

    //            auto spritecache = SpriteFrameCache::getInstance();
    //            spritecache->addSpriteFramesWithFile(file);
    //            const auto& frames = spritecache->getSpriteFrames();

    //            std::vector<std::string> plistEntries;

    //            for (auto&& iter : frames)
    //            {
    //                auto spriteFrame = iter.second;
    //                plistEntries.emplace_back(spriteFrame->getName().data());
    //            }
    //            std::sort(plistEntries.begin(), plistEntries.end());
    //            static int current_item = 0;
    //            ImGui::PushID(id.c_str());
    //            if (ImGui::BeginCombo("##", plistEntries[0].data()))
    //            {
    //                for (int i = 0; i < plistEntries.size(); i++)
    //                {
    //                    bool is_selected = (current_item == i);  // Check if this item is selected
    //                    if (ImGui::Selectable(plistEntries[i].data(), is_selected))
    //                        current_item = i;  // Update the selected item
    //                    if (is_selected)
    //                        ImGui::SetItemDefaultFocus();
    //                }
    //                ImGui::EndCombo();
    //            }
    //            ImGui::PopID();
    //            ImGui::SameLine();
    //            if (ImGui::Button(plist.c_str()))
    //            {
    //                addToApp = true;
    //            }
    //            ImGui::SameLine();
    //            auto background = Sprite::createWithSpriteFrameName(plistEntries[current_item]);
    //            ImGui::SameLine();
    //            if (background && addToApp)
    //            {
    //                AxNode* axNode = new AxNode;
    //                axNode->node   = background;
    //                //   axNode->axClass = new std::string("ax::SpriteFrame");
    //                axNode->spriteType = SpriteType::plist;
    //                axNode->node->setName(plistEntries[current_item]);

    //                if (add2Root || !_selectedAxNode)
    //                {
    //                    _target->addChild(axNode->node);
    //                    axNode->node->setPosition(200 + AXRANDOM_MINUS1_1() * 20, 200 + AXRANDOM_MINUS1_1() * 20);
    //                }
    //                else
    //                {
    //                    axNode->node->setPosition(_selectedAxNode->node->getPosition().x + AXRANDOM_MINUS1_1() *
    //                    20,
    //                                              _selectedAxNode->node->getPosition().y + AXRANDOM_MINUS1_1() *
    //                                              20);

    //                    _selectedAxNode->node->setColor(_selectedAxNode->shadow->getColor());
    //                    _selectedAxNode->node->addChild(axNode->node);
    //                }

    //                axNode->shadow = new ax::Node;
    //                axNode->shadow->setColor(axNode->node->getColor());
    //                axNode->shadow->setLocalZOrder(axNode->node->getLocalZOrder());
    //                axNode->shadow->setGlobalZOrder(axNode->node->getGlobalZOrder());
    //                axNode->shadow->setPosition(-2000, -2000);

    //                _selectedAxNode = axNode;
    //                //   drawCrossAir(_selectedAxNode->node->getPosition(), true);
    //                //      axNodeList.emplace_back(_selectedAxNode);
    //                //         _nodeListPos++;
    //            }
    //            ax::extension::ImGuiPresenter::getInstance()->image(background, ImVec2(256, 256));
    //        }
    //    }
    //    if (showSprites)
    //    {
    //        for (const auto& file : fileList)
    //        {
    //            /*       if (file.contains(plist.substr(0, plist.size() - 6)))
    //                       continue;*/

    //            auto texture = Director::getInstance()->getTextureCache()->addImage(file.c_str());
    //            if (texture)
    //            {
    //                ImTextureID texID = (ImTextureID)(intptr_t)texture;
    //                ImGui::PushID(texID);
    //                bool ret = ImGui::ImageButton(
    //                    "", texID, ImVec2(texture->getContentSize().width / 2, texture->getContentSize().height /
    //                    2));
    //                ImGui::PopID();
    //                if (ret)
    //                {
    //                    objectPath = texture->getPath().c_str();
    //                    // PeEi           addAxmolObjects(addMethod::New);
    //                };
    //                if (x < 5)
    //                {
    //                    ImGui::SameLine();
    //                }
    //                else
    //                    x = 0;
    //                x++;
    //            }
    //        }
    //    }

    //    ImGui::End();
    //}
}

void LiveEditor::ShowObjectsWindow()
{
    bool keep_open = true;
    {
        ImGui::Begin("::Objects", &keep_open, ImGuiWindowFlags_AlwaysAutoResize);

        // const char* items[axmolObjectsSize];
        // static int item_current = 0;
        // for (int i = 0; i < ase_objFunc.size(); i++)
        //{
        //     items[i]        = ase_objFunc[i].c_str();
        //     axmolObjects[i] = false;
        // }
        // ImGui::Combo("##", &item_current, items, ase_objFunc.size());
        // ImGui::SameLine();
        // axmolObjects[item_current] = true;

        if (ImGui::Button("::Create"))
        {
            // PeEi                     addAxmolObjects(addMethod::New);
        }
        ImGui::SameLine();

        ImGui::Checkbox("Root", &add2Root);

        // State to track selected items
        static int selectedItem = -1;
        const char* items[axmolObjectsSize];
        const char* categories[] = {"ax::ui ", " Vegetables ", " Dairy "};

        // for (int i = 0; i < ase_objFunc.size(); i++)
        //{
        //     items[i]        = ase_objFunc[i].c_str();
        // }

        ImGuiTreeNodeFlags itemFlags = ImGuiTreeNodeFlags_Selected;  // ImGuiTreeNodeFlags_Leaf;
        // Begin the tree structure
        for (int i = 0; i < _objects.size(); i++)
        {
            // Use TreeNodeEx for customization (e.g., open by default)
            ImGuiTreeNodeFlags nodeFlags = ImGuiTreeNodeFlags_Leaf;
            if (ImGui::TreeNodeEx(_objects[i].c_str(), nodeFlags))
            {
                ;

                // if (selectedItem ==  i * 10)  // Unique ID for each item
                //     itemFlags;
                // else
                //     itemFlags = 0;

                if (ImGui::Selectable(_objects[i].c_str()))
                {
                    selectedItem    = i * 10;  // Update selected item
                    axmolObjects[i] = true;
                }

                ImGui::TreePop();  // Close the tree node
            }
        }
        ImGui::End();
        //// Example data for the tree
        // const char* categories[] = {"Fruits", "Vegetables", "Dairy"};
        // const char* fruits[]     = {"Apple", "Banana", "Cherry"};
        // const char* vegetables[] = {"Carrot", "Broccoli", "Spinach"};
        // const char* dairy[]      = {"Milk", "Cheese", "Yogurt"};

        //// State to track selected items
        // selectedItem = -1;

        //// Begin the tree structure
        // for (int i = 0; i < IM_ARRAYSIZE(categories); i++)
        //{
        //     // Use TreeNodeEx for customization (e.g., open by default)
        //     ImGuiTreeNodeFlags nodeFlags = ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_OpenOnDoubleClick;
        //     if (ImGui::TreeNodeEx(categories[i], nodeFlags))
        //     {
        //         // Display selectable items under each tree node
        //         const char** items = nullptr;
        //         int itemCount      = 0;

        //        if (i == 0)
        //        {
        //            items     = fruits;
        //            itemCount = IM_ARRAYSIZE(fruits);
        //        }
        //        else if (i == 1)
        //        {
        //            items     = vegetables;
        //            itemCount = IM_ARRAYSIZE(vegetables);
        //        }
        //        else if (i == 2)
        //        {
        //            items     = dairy;
        //            itemCount = IM_ARRAYSIZE(dairy);
        //        }

        //        for (int j = 0; j < itemCount; j++)
        //        {
        //            ImGuiTreeNodeFlags itemFlags = ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;
        //            if (selectedItem == j + i * 10)  // Unique ID for each item
        //                itemFlags |= ImGuiTreeNodeFlags_Selected;

        //            if (ImGui::Selectable(items[j], selectedItem == j + i * 10))
        //            {
        //                selectedItem = j + i * 10;  // Update selected item
        //            }
        //        }

        //        ImGui::TreePop();  // Close the tree node
        //    }
        //}

        //    Explanation:
        //
        //    TreeNodeEx:
        //
        // Used to create a tree node with additional flags for customization.
        // ImGuiTreeNodeFlags_OpenOnArrow and ImGuiTreeNodeFlags_OpenOnDoubleClick allow intuitive interaction.
        //
        // Selectable Items:
        //
        // Items under each tree node are displayed using ImGui::Selectable.
        // A unique ID (j + i * 10) ensures each item is uniquely identifiable.
        //
        // State Management:
        //
        // selectedItem tracks the currently selected item across the tree.
        //
        // TreePop:
        //
        // Ensures proper nesting by closing the tree node after adding child items.
        //
        // This example is modular and can be extended to include more categories or dynamic data.
    }

    // if (ImGui::CollapsingHeader("::Live"))
    //{
    //     bool scan = ImGui::Button("::Scan");
    //     // ImGui::SameLine();
    //     // drawPropertyTree();
    //     /*           ImGui::SameLine();
    //                if (ImGui::Button("::scene::show"))
    //                {
    //                }*/

    //    //// ImGui::SameLine();
    //    // if (ImGui::Button("::create::source"))
    //    //{
    //    //     createSource();
    //    // }
    //    //                     if (ImGui::Button("::Live::Load"))
    //    {
    //        serializeNodeTree();
    //        //  createSource();
    //    }

    //    if (ImGui::Button("::Load"))
    //    {
    //        loadFile();
    //    }
    //    ImGui::SameLine();
    //    if (ImGui::Button("::Save"))
    //    {
    //        saveFile();
    //        //  serializeNodeTree();
    //        //  createSource();
    //    }
    //    if (ImGui::Button("::Load::Json"))
    //    {
    //        serializeNodeTree();
    //        //  createSource();
    //    }
    //    ImGui::SameLine();
    //    if (ImGui::Button("::Save::Json"))
    //    {
    //        serializeNodeTree();
    //        //  createSource();
    //    }
    //    if (ImGui::Button("::Save::C++"))
    //    {
    //        serializeNodeTree();
    //        createSource();
    //    }
    //    if (ImGui::Button("::Debug"))
    //    {
    //        serializeNodeTree();
    //        //  createSource();
    //    }

    //    // ImGui::SameLine();
    //    // if (ImGui::Button("::scene::tree"))
    //    //{

    //    //    //    drawDirection
    //    //    // PeEi Implement it
    //    //    //      createSources(&p_open);

    //    //    // DrawTreeNode(_target);
    //    //}

    //    // ImGui::SameLine();
    //    // if (ImGui::Button("::scene::watch"))
    //    //{
    //    //     // addAxmolObjects(addMethod::New);
    //    // }

    //    // ImGui::SameLine();
    //    // if (ImGui::Button("::log::window"))
    //    //{
    //    //     // PeEi Implement it
    //    //     //      createSources(&p_open);
    //    // }

    //    // ImGui::SameLine();
    //    // if (ImGui::Button("::log::folder"))
    //    //{
    //    //     // PeEi Implement it
    //    //     //      createSources(&p_open);
    //    // }
    //}
}

void LiveEditor::CloneNode()
{

    //+(CCNode*)cloneCCNode : (CCNode*)source
    //{
    //    CCNode* clone = [CCNode node];
    //    for (CCNode* srcSubnode in source.children)
    //    {

    //        CCNode* subnode;

    //        if ([srcSubnode isKindOfClass:[CCSprite class]])
    //        {  // only CCSprites are copied, add other subclasses if you need to
    //            CCSprite* srcSprite               = (CCSprite*)srcSubnode;
    //            subnode                           = [CCSprite spriteWithTexture:srcSprite.texture];
    //            ((CCSprite*)subnode).displayFrame = srcSprite.displayFrame;
    //        }
    //        else
    //        {
    //            subnode = [self cloneCCNode:srcSubnode];
    //        }

    //        subnode.rotation    = srcSubnode.rotation;
    //        subnode.position    = srcSubnode.position;
    //        subnode.anchorPoint = srcSubnode.anchorPoint;
    //        subnode.zOrder      = srcSubnode.zOrder;
    //        [clone addChild:subnode];
    //    }
    //    return clone;
    //}

    if (_selectedAxNode && _selectedAxNode->node)
    {
        AxNode* axNode     = new AxNode;
        //  axNode->infoIntern = new std::string("");

        auto result = functionMap.find(_selectedAxNode->axClass->data());
        if (result != functionMap.end())
        {
            beAClone = true;
            functionMap[_selectedAxNode->axClass->data()].axObjectFunc(*this, axNode);
            axNode->axClass = new std::string(_selectedAxNode->axClass->data());
            beAClone        = false;
        }
        else
        {
            AXLOGD("Not Supported Object: {} in =>  {}", _selectedAxNode->axClass->data(), __FUNCTION__);
            // std::string scene = "";
            // scene.append(typeID.c_str());
            // axNode->node->setName(scene);
        }

        //    axNode->node->setTag(nr);

        if (!axNode->node)
        {
            AXLOGD("ERROR creating new object");
            //        return nullptr;
        }

        for (auto&& child : _selectedAxNode->getChildren())
        {
            //        functionMap[child->axClass->data()].axObjectFunc(*this, axNode);

            // CCNode* subnode;

            // if ([srcSubnode isKindOfClass:[CCSprite class]])
            //{  // only CCSprites are copied, add other subclasses if you need to
            //     CCSprite* srcSprite               = (CCSprite*)srcSubnode;
            //     subnode                           = [CCSprite spriteWithTexture:srcSprite.texture];
            //     ((CCSprite*)subnode).displayFrame = srcSprite.displayFrame;
            // }
            // else
            //{
            //     subnode = [self cloneCCNode:srcSubnode];
            // }

            // subnode.rotation    = srcSubnode.rotation;
            // subnode.position    = srcSubnode.position;
            // subnode.anchorPoint = srcSubnode.anchorPoint;
            // subnode.zOrder      = srcSubnode.zOrder;
            //[clone addChild:subnode];
        }

        // Vec2 parentPos = _target->getPosition();
        // if (_selectedAxNode && _selectedAxNode->node)
        //{
        //     auto parent = _selectedAxNode->node->getParent();
        //     if (parent)
        //     {
        //         parentPos = parent->getPosition();
        //     }
        // }
        // axNode->node ->setRotation(_selectedAxNode->node->getRotation());
        // axNode->node->setContentSize(_selectedAxNode->getContentSize());
        // axNode->node->setScaleX(_selectedAxNode->getScaleX());
        // axNode->node->setScaleY(_selectedAxNode->getScaleY());
        // axNode->node->setRotationSkewX(_selectedAxNode->getRotationSkewX());
        // axNode->node->setRotationSkewY(_selectedAxNode->getRotationSkewY());

        // axNode->shadow = new ax::Node;
        // axNode->shadow->setColor(axNode->node->getColor());
        // axNode->shadow->setLocalZOrder(axNode->node->getLocalZOrder());
        // axNode->shadow->setGlobalZOrder(axNode->node->getGlobalZOrder());
        // axNode->shadow->setPosition(-2000, -2000);
        // axNode->shadow->setVisible(false);

        if (add2Root || !_selectedAxNode)
        {
            posCrosshair = Vec2(200 + AXRANDOM_MINUS1_1() * 20, 200 + AXRANDOM_MINUS1_1() * 20);
            axNode->node->setPosition(posCrosshair);
            _target->addChild(axNode->node);
            axNode->parent = _target;
        }
        else
        {
            posCrosshair = Vec2(AXRANDOM_MINUS1_1() * 20, AXRANDOM_MINUS1_1() * 20);
            axNode->node->setPosition(posCrosshair);
            // A freshly created node's shadow stays null until the next scene-tree rescan
            // sets it up (see AxNode's default constructor), so it must be null-checked here.
            if (axNode->shadow)
                axNode->shadow->setPosition(axNode->node->getPosition());
            _selectedAxNode->node->addChild(axNode->node);
            //      _selectedAxNode->shadow->addChild(axNode->node);
            axNode->parent = _selectedAxNode->node;
        }
        _selectedAxNode = axNode;
        drawCrossAir();
    }
}

void LiveEditor::DeleteNode()
{
    if (_selectedAxNode && _selectedAxNode->node)
    {
        auto it = axNodeList.begin();
        while (it != axNodeList.end())
        {
            if ((*it)->node == _selectedAxNode->node)
            {
                // removeFromParentAndCleanup(true) already releases the node (it balances the
                // retain() addChild did), so an extra release() here was a use-after-free once
                // that was the node's last reference.
                _selectedAxNode->node->removeFromParentAndCleanup(true);

                it                    = axNodeList.erase(it);
                _selectedAxNode->node = nullptr;
                _selectedAxNode       = nullptr;
                _drawNodeCrosshair->clear();

                // toDo:   remove proberty stuff (e.g.: physic body/shape)

                break;
            }
            else
                ++it;
        }
    }
}

void LiveEditor::ShowTreeWindow()
{
    bool keep_open = true;
    ImGui::Begin("::Scene::Tree", &keep_open, ImGuiWindowFlags_AlwaysAutoResize);

    ImGui::Checkbox("Log Actions", &logActions);

    deleteNode = -1;
    cloneNode  = -1;
    axNodeList.clear();
   

    //   if (scanNodeTreeAgain || ImGui::Button("Scan"))
    {
    
    resetCounters = true;
        createXMLTree(_target);
    resetCounters     = false;
        scanNodeTreeAgain = false;
    }

    // if (_selectedAxNode && _selectedAxNode->node)
    //{
    //     //    drawPropertyTree();
    //     std::string str = std::format("::obj::properties");

    //    auto id = typeid(*_selectedAxNode->node).name() + 6;
    //    str     = std::format("::'{}'::Properties", id);

    //    // if (ImGui::CollapsingHeader(str.c_str(),false))
    //    ImGui::Text(str.c_str());

    //}
    ImGui::End();
    if (_selectedAxNode && _selectedAxNode->node)
    {
        ShowPropertyWindow();
    }
    if (deleteNode == 1)
    {
        DeleteNode();
    }
    if (cloneNode > -1 && _selectedAxNode && _selectedAxNode->node)
    {
        if (_selectedAxNode && _selectedAxNode->node)
        {

            //  {  // LiveEditor internas
            auto axNode    = new AxNode;
            axNode->id     = 3000;                   // nr++;
            axNode->parent = _selectedAxNode->node;  //->getParent();

            axNode->node = createClone();
            if (axNode->node)
            {
                axNode->axClass = new std::string(_selectedAxNode->axClass->data());
                axNode->name    = new std::string(_selectedAxNode->name->c_str());

                axNode->node->setColor(_selectedAxNode->node->getColor());

                axNode->node->setPosition(_selectedAxNode->node->getPosition().x + AXRANDOM_MINUS1_1() * 20,
                                          _selectedAxNode->node->getPosition().y + AXRANDOM_MINUS1_1() * 20);

                axNode->node->setScale(_selectedAxNode->node->getScale());
                axNode->node->setGlobalZOrder(_selectedAxNode->node->getGlobalZOrder());
                //         axNode->node->setLocalZOrder(_selectedAxNode->node->getLocalZOrder());
                axNode->node->setAnchorPoint(_selectedAxNode->node->getAnchorPoint());
                axNode->node->setVisible(true);

                // axNode->shadow = new ax::Node;
                // axNode->shadow->setColor(axNode->node->getColor());
                // axNode->shadow->setPosition(axNode->node->getPosition());
                // axNode->shadow->setScale(axNode->node->getScale());
                // axNode->shadow->setGlobalZOrder(axNode->node->getGlobalZOrder());
                // axNode->shadow->setLocalZOrder(axNode->node->getLocalZOrder());
                if (axNode->parent && !add2Root)
                    axNode->parent->addChild(axNode->node, 1);
                else
                    _target->addChild(axNode->node, 1);

                axNodeList.emplace_back(axNode);

                _selectedAxNode = axNode;
                //            drawCrossAir(_selectedAxNode->node->getPosition());
            }
        }
    }
}

void LiveEditor::ShowSettingsWindow()
{
    bool keep_open = true;
    //   ImGui::SetNextItemOpen(true, ImGuiCond_Once);
    if (ImGui::BeginChild("::Settings"), ImGuiWindowFlags_AlwaysAutoResize)
    {
        ImGui::SetNextItemOpen(true, ImGuiCond_Once);
        if (ImGui::TreeNodeEx("::Map"))
        {

            //    Grid::GritType gritType;

            static bool r14 = true;
            ImGui::RadioButton("Orthogonal", r14);

            /*                   ImGui::SameLine();
                               static bool r15 = false;
                               ImGui::RadioButton("Isometric", r15);

                               ImGui::SameLine();
                               static bool r16 = false;
                               ImGui::RadioButton("Hexagonal", r16);

                               ImGui::SameLine();
                               static bool r17 = false;
                               ImGui::RadioButton("Triagonal", r17);*/

            //  ImGui::PushID(_id++);
            ImGui::Checkbox("Visible", &grid.visible);
            //    ImGui::PopID();

            ImGui::SameLine();
            ImGui::PushID("gridSnap");
            ImGui::Checkbox("Snap", &grid.snap);
            ImGui::PopID();
            // ImGui::SameLine();
            // ImGui::Checkbox("Flip", &grid.flip);

            ImGui::SameLine();
            ImGui::Checkbox("Show crosshair", &grid.cross);
            if (!grid.cross)
                _drawNodeCrosshair->clear();
            else if (_selectedAxNode)
            {
                if (_selectedAxNode->node)
                {
                    //                drawCrossAir(_selectedAxNode->node->getPosition());
                }
            }
            ImGui::SameLine();
            ImGui::InputFloat("Global Z", &grid.globalZOrder);
            static float col22[4] = {1.0f, 0.0f, 0.2f, 0.5f};
            ImGui::ColorEdit4("Grid color", col22);
            grid.color = ax::Color(col22[0], col22[1], col22[2], col22[3]);
            //      ImGui::PopItemWidth();

            static bool snapGridSize = false;
            ImGui::PushID("gridSnapS");
            ImGui::Checkbox("Snap", &snapGridSize);
            ImGui::PopID();
            ImGui::SameLine();
            auto s         = grid.size;
            float _size[2] = {s.x, s.y};
            ImGui::DragFloat2("Size", _size);
            grid.size = {_size[0], _size[1]};
            if (grid.size.x < 2)
                grid.size.x = 2;
            if (grid.size.y < 2)
                grid.size.y = 2;

            if (snapGridSize)
            {
                grid.size.y = grid.size.x;
            }

            static bool snapStartPos = false;
            ImGui::PushID("gridSnapSt");
            ImGui::Checkbox("Snap", &snapStartPos);
            ImGui::PopID();

            ImGui::SameLine();
            auto pos      = grid.start;
            float _pos[2] = {pos.x, pos.y};
            ImGui::DragFloat2("Start Pos", _pos);
            grid.start = {_pos[0], _pos[1]};
            if (snapStartPos)
            {
                grid.start.y = grid.start.x;
            }
            ImGui::InputFloat("Scale Step", &scaleStep);
            ImGui::SameLine();
            ImGui::InputFloat("Rotation Step", &rotationStep);
            ImGui::TreePop();
        }
        ImGui::EndChild();
    }
    ImGui::EndChild();
}

void LiveEditor::ShowPropertyWindow()
{
    if (_selectedAxNode && _selectedAxNode->node)
    {
        // if (_selectedAxNode->parent "ax::Menu")
        //{
        // }
        // if (_selectedAxNode->axClass->contains("ax::DrawNode"))
        //{
        //     return;
        // }
        bool keep_open  = true;
        std::string str = fmt::format("::Scene::Tree::Properties");
        if (!_selectedAxNode->axClass->empty())
        {
            str = fmt::format("::Scene::Tree::Properties  {}\n", _selectedAxNode->axClass->c_str());
        }

        ImGui::Begin(str.c_str(), &keep_open, ImGuiWindowFlags_AlwaysAutoResize);

        // static const char* startPosItems[] = {
        //     /*"Center to Screen",*/ "Bottom Left (0, 0)",
        //     /*              "Left Top to Screen (0, TOP)",*/
        // };
        // static const char* current_item = startPosItems[0];  // Index of the selected item

        //// Create a combo box
        // if (ImGui::BeginCombo("StartPos", current_item))
        //{
        //     for (int i = 0; i < IM_ARRAYSIZE(startPosItems); i++)
        //     {
        //         bool is_selected = (current_item == startPosItems[i]);
        //         if (ImGui::Selectable(startPosItems[i], is_selected))
        //             current_item = startPosItems[i];  // Update selected item

        //        // Set the initial focus when opening the combo (optional)
        //        if (is_selected)
        //        {
        //            screenMiddle = bool(i);
        //            ImGui::SetItemDefaultFocus();
        //        }
        //    }
        //    ImGui::EndCombo();
        //}
        screenMiddle = false;

        // _selectedAxNode is lost, deleted..et
        if (_selectedAxNode->node->getReferenceCount() != 1)
        {
            //        AXLOGD("======================   getReferenceCount {}",
            //        _selectedAxNode->node->getReferenceCount());
            //     _selectedAxNode = nullptr;
            // ImGui::End();
            // return;
        }

        auto pos      = _selectedAxNode->node->getPosition();
        auto posDelta = pos;

        if (screenMiddle)
        {
            posDelta = Vec2(pos - _center);
        }

        float _pos[2] = {round(posDelta.x), round(posDelta.y)};

        //  ImGui::DragFloat2((current_item[0] == 'C') ? "Delta Position" : "Position", _pos);
        ImGui::DragFloat2("Position", _pos);
        pos      = Vec2(_pos[0], _pos[1]);
        posDelta = pos;
        if (screenMiddle)
        {
            posDelta = Vec2(_center + pos);
        }
        _selectedAxNode->node->setPosition(posDelta);

        float _scale[3] = {_selectedAxNode->node->getScaleX(), _selectedAxNode->node->getScaleX(),
                           _selectedAxNode->node->getScaleY()};
        ImGui::DragFloat3("Scale", _scale, 0.025f);
        if (auto scale_0 = _selectedAxNode->node->getScaleX(); scale_0 != _scale[0])
        {
            _selectedAxNode->node->setScale(_scale[0]);
        }
        else
        {
            _selectedAxNode->node->setScaleX(_scale[1]);
            _selectedAxNode->node->setScaleY(_scale[2]);
        }

        float rotation[3] = {_selectedAxNode->node->getRotationSkewX(), _selectedAxNode->node->getRotationSkewX(),
                             _selectedAxNode->node->getRotationSkewY()};

        // if (rotation[0] > 359)
        //{
        //     rotation[0] = 0;
        //     _selectedAxNode->node->setRotation(rotation[0]);
        // }
        // else if (rotation[0] < 0.0f)
        //{
        //     rotation[0] = 359;
        //     _selectedAxNode->node->setRotation(rotation[0]);
        // }
        // if (rotation[1] > 359)
        //{
        //     rotation[1] = 0;
        //     _selectedAxNode->node->setRotationSkewX(rotation[1]);
        // }
        // else if (rotation[1] < 0.0f)
        //{
        //     rotation[1] = 359;
        //     _selectedAxNode->node->setRotationSkewX(rotation[1]);
        // }
        // if (rotation[2] > 359)
        //{
        //     rotation[2] = 0;
        //     _selectedAxNode->node->setRotationSkewY(rotation[2]);
        // }
        // else if (rotation[2] < 0.0f)
        //{
        //     rotation[2] = 359;
        //     _selectedAxNode->node->setRotationSkewY(rotation[2]);
        // }

        bool res = ImGui::DragFloat3("Rotation", rotation, 1.0f);
        if (res)
        {
            if (_selectedAxNode->node->getRotationSkewX() != rotation[0])
            {
                _selectedAxNode->node->setRotation(rotation[0]);
            }
            else
            {
                _selectedAxNode->node->setRotationSkewX(rotation[1]);
                _selectedAxNode->node->setRotationSkewY(rotation[2]);
            }
        }

        auto contentSize = _selectedAxNode->node->getContentSize();
        float _cont[2]   = {contentSize.x, contentSize.y};
        ImGui::DragFloat2("Content Size", _cont);
        _selectedAxNode->node->setContentSize({_cont[0], _cont[1]});

        ImGui::SameLine();
        ImGui::PushID("fITw");
        if (ImGui::Button("Fit to Window"))
        {
            Vec2 sp     = _selectedAxNode->node->getContentSize();
            float scale = _windowSize.x / sp.x;
            //        _selectedAxNode->node->setContentSize(_windowSize);
            _selectedAxNode->node->setScale(scale);
        }
        ImGui::PopID();

        auto anchor    = _selectedAxNode->node->getAnchorPoint();
        float _anch[2] = {anchor.x, anchor.y};
        ImGui::DragFloat2("Anchor Point", _anch);
        _selectedAxNode->node->setAnchorPoint({_anch[0], _anch[1]});

        int localZOrder = _selectedAxNode->node->getLocalZOrder();
        ImGui::InputInt("Local Z", &localZOrder);
        if (_selectedAxNode->node->getLocalZOrder() != localZOrder)
            _selectedAxNode->node->setLocalZOrder(localZOrder);

        float globalZOrder = _selectedAxNode->getGlobalZOrder();
        ImGui::InputFloat("Global Z", &globalZOrder);
        if (_selectedAxNode->node->getGlobalZOrder() != globalZOrder)
            _selectedAxNode->setGlobalZOrder(globalZOrder);

        auto visible2 = _selectedAxNode->node->isVisible();
        ImGui::PushID("VV");
        ImGui::Checkbox("Visible", &visible2);
        ImGui::PopID();
        if (visible2 != _selectedAxNode->node->isVisible())
            _selectedAxNode->node->setVisible(visible2);
        ImGui::SameLine();
        static char str1[256] = "";
        if (_selectedAxNode)
        {
            strcpy(str1, _selectedAxNode->node->getName().data());
            ImGui::InputText("setName", str1, IM_ARRAYSIZE(str1));
            std::string str = fmt::format("{}", str1);
            // CHECK for dublicates!!!!
            // PeEi

            _selectedAxNode->node->setName(str);
        }

        // static float col22[4] = {1.0f, 0.0f, 0.2f, 1.0};
        // ImGui::ColorEdit4("Color", col22);
        //_selectedAxNode->node->setColor(ax::Color32(ax::Color(col22[0], col22[1], col22[2], col22[3])));

        auto result = functionMap.find(_selectedAxNode->axClass->data());
        if (result != functionMap.end())
        {
            functionMap[_selectedAxNode->axClass->data()].axObjectProperties(*this, _selectedAxNode);
        }
        else
        {
            AXLOGD("Object: {} in =>  {}", _selectedAxNode->axClass->data(), __FUNCTION__);
            // std::string scene = "";
            // scene.append(typeID.c_str());
            // axNode->node->setName(scene);
        }

        //   drawDeapPropertyTree(_selectedAxNode);
    }
    ImGui::End();
}

// void LiveEditor::drawDeapPropertyTree(ax::Node* node)
//{
//     if (_selectedAxNode)  // tree +1
//     {
//         auto menuItemImage = dynamic_cast<ax::MenuItemImage*>(_selectedAxNode->node);
//         if (menuItemImage)
//         {
//
//             for (auto&& image : menuItemImage->getChildren())
//             {
//                 auto sprite = dynamic_cast<ax::Sprite*>(image);
//                 probertySprite(sprite);
//             }
//             return;
//         }
//
//         auto menuItemLabel = dynamic_cast<ax::MenuItemLabel*>(_selectedAxNode->node);
//         if (menuItemLabel)
//         {
//
//             for (auto&& la : menuItemLabel->getChildren())
//             {
//                 auto label = dynamic_cast<ax::Label*>(la);
//                 probertyLabel(label);
//             }
//             return;
//         }
//
//         auto menuItemSprite = dynamic_cast<ax::MenuItemSprite*>(_selectedAxNode->node);
//         if (menuItemSprite)
//         {
//             for (auto&& la : menuItemSprite->getChildren())
//             {
//                 auto sprite = dynamic_cast<ax::Sprite*>(la);
//                 probertySprite(sprite);
//             }
//             return;
//         }
//         auto button = dynamic_cast<ax::ui::Button*>(_selectedAxNode->node);
//         probertyButton(button);
//
//         auto label = dynamic_cast<ax::Label*>(_selectedAxNode->node);
//         probertyLabel(label);
//
//         auto sprite = dynamic_cast<ax::Sprite*>(_selectedAxNode->node);
//         probertySprite(sprite);
//     }
// }

//{
//    auto texture            = node->getTexture();
//    std::string texturePath = texture->getPath();
//    std::filesystem::path fpath(texturePath);
//
//    std::string filename  = fpath.filename().string();
//    std::string directory = fpath.string();
//    int contentPos        = directory.find_first_of("Content") - 8;
//    std::string dir       = directory;
//    if (contentPos > -1)
//    {
//        directory = directory.substr(contentPos);
//    }
//    std::string ss = "";
//    // ss.append(dir);
//    std::string path = directory.substr(0, directory.length() - filename.length());
//
//    ImGui::PushID(node);
//    bool pressed = ImGui::Button("...");  // remove size argument (ImVec2) to auto-resize
//    ImGui::PopID();
//    if (pressed)
//    {
//        fs::path currentDir = fs::path(".");
//        selectedFileProperty.clear();
//        //     currentDir  = (path.empty()) ? DEMO_PATH : directory;
//        showAssets  = true;
//        nodeCurrent = node;
//    }
//    if (showAssets)
//    {
//        if (!selectedFileProperty.empty())
//        {
//            showAssets = false;
//            selectedFileProperty.clear();
//            texturePath = texture->getPath();
//            nodeCurrent->setTexture(currentLEDir);
//            texturePath = texture->getPath();
//        };
//    }
//    ImGui::SameLine();
//
//    // contentPos = texturePath.find_last_of("Content") - 8;
//    dir = texturePath;
//    // if (contentPos > -1)
//    //{
//    //     dir = dir.substr(contentPos);
//    // }
//
//    ImGui::TextWrapped("%s", dir.c_str());
//    ax::extension::ImGuiPresenter::getInstance()->image(node, ImVec2(256, 256));
//}

void LiveEditor::probertyButton(ax::ui::Button* node)
{
    static ax::ui::Button* nodeCurrentN = nullptr;
    static ax::ui::Button* nodeCurrentP = nullptr;
    static ax::ui::Button* nodeCurrentD = nullptr;

    static bool showAssetsN = false;
    static bool showAssetsP = false;
    static bool showAssetsD = false;

    if (node)
    {
        auto nF = node->getNormalFile();
        auto pF = node->getPressedFile();
        auto dF = node->getDisabledFile();

        bool pressedN = ImGui::Button("Normal...");  // remove size argument (ImVec2) to auto-resize
        if (pressedN)
        {
            selectedFileProperty.clear();
            showAssets   = true;
            showAssetsN  = true;
            nodeCurrentN = node;
        }
        if (showAssetsN)
        {
            if (!selectedFileProperty.empty())
            {
                showAssets  = false;
                showAssetsN = false;
                selectedFileProperty.clear();
                nodeCurrentN->loadTextureNormal(currentLEDir);
            };
        }
        auto spriteN  = node->getRendererNormal();
        auto textureN = spriteN->getTexture();
        ImGui::SameLine();
        ImGui::TextWrapped("%s", nF.file.c_str());

        ax::extension::ImGuiPresenter::getInstance()->image(spriteN, ImVec2(256, 256));

        bool pressedP = ImGui::Button("Pressed...");  // remove size argument (ImVec2) to auto-resize
        if (pressedP)
        {
            selectedFileProperty.clear();
            showAssets   = true;
            showAssetsP  = true;
            nodeCurrentP = node;
        }
        ImGui::SameLine();
        if (showAssetsP)
        {
            if (!selectedFileProperty.empty())
            {
                showAssets  = false;
                showAssetsP = false;
                selectedFileProperty.clear();
                nodeCurrentP->loadTexturePressed(currentLEDir);
            };
        }
        ImGui::TextWrapped("%s", pF.file.c_str());
        auto spriteP  = node->getRendererClicked();
        auto textureP = spriteP->getTexture();
        ax::extension::ImGuiPresenter::getInstance()->image(spriteP, ImVec2(256, 256));

        bool pressedD = ImGui::Button("Disabled...");  // remove size argument (ImVec2) to auto-resize
        if (pressedD)
        {
            selectedFileProperty.clear();
            showAssets   = true;
            showAssetsD  = true;
            nodeCurrentD = node;
        }
        if (showAssetsD)
        {
            if (!selectedFileProperty.empty())
            {
                showAssets  = false;
                showAssetsD = false;
                selectedFileProperty.clear();
                nodeCurrentD->loadTextureDisabled(currentLEDir);
            }
        }

        ImGui::SameLine();
        ImGui::TextWrapped("%s", dF.file.c_str());
        auto spriteD  = node->getRendererDisabled();
        auto textureD = spriteD->getTexture();
        ax::extension::ImGuiPresenter::getInstance()->image(spriteD, ImVec2(256, 256));
    }
}

// void LiveEditor::probertyLabel(ax::Label* label)
//{
//     struct aFont
//     {
//         std::string type;
//         std::string path;
//         float size;
//     };
//
//     aFont a;
//
//     if (label)
//     {
//         auto labelType = label->getLabelType();
//         switch (labelType)
//         {
//         case ax::Label::LabelType::TTF:
//         {
//             //           AXLOGD("ax::Label::LabelType::TTF");
//
//             auto aTTFConfig = label->getTTFConfig();
//             a.type          = "TTF";
//             a.path          = aTTFConfig.fontFilePath;
//             a.size          = aTTFConfig.fontSize;
//             break;
//         }
//         case ax::Label::LabelType::STRING_TEXTURE:
//         {
//             AXLOGD("ax::Label::LabelType::STRING_TEXTURE");
//             a.type = "STRING_TEXTURE";
//             a.path = label->getSystemFontName();
//             a.size = label->getSystemFontSize();
//             break;
//         }
//         case ax::Label::LabelType::BMFONT:
//         {
//             AXLOGD("BMFONT getSystemFontSize/Name {}/{}", label->getSystemFontSize(),
//                    label->getSystemFontName().data());
//             a.type = "BMFONT";
//             a.path = label->getSystemFontName();
//             a.size = label->getBMFontSize();
//             break;
//         }
//         case ax::Label::LabelType::CHARMAP:
//         {
//             AXLOGD("ax::Label::LabelType::CHARMAP");
//             a.type = "CHARMAP";
//             a.path = "CHARMAP_PATH";
//             a.size = 99.99f;
//             break;
//         }
//
//         default:
//             break;
//         }
//
//         ImGui::TextWrapped("%s", a.type.c_str());
//
//         static char str1[256] = "";
//         strcpy(str1, a.path.c_str());
//         ImGui::TextWrapped("%s", str1);
//
//         float lfSize = a.size;
//         ImGui::PushID("LFSize");
//         ImGui::InputFloat("Size", &lfSize);
//         ImGui::PopID();
//
//         static char str2[256] = "";
//         strcpy(str2, label->getString().data());
//         ImGui::InputText("String", str2, IM_ARRAYSIZE(str1));
//         label->setString(str2);
//     }
// }

// void LiveEditor::probertySprite(ax::Sprite* node)
//{
//     static ax::Sprite* nodeCurrent = nullptr;
//
//     if (node)
//     {
//         auto texture            = node->getTexture();
//         std::string texturePath = texture->getPath();
//         std::filesystem::path fpath(texturePath);
//
//         std::string filename  = fpath.filename().string();
//         std::string directory = fpath.string();
//         int contentPos        = directory.find_first_of("Content") - 8;
//         std::string dir       = directory;
//         if (contentPos > -1)
//         {
//             directory = directory.substr(contentPos);
//         }
//
//         std::string path = directory.substr(0, directory.length() - filename.length());
//
//         ImGui::PushID(node);
//         bool pressed = ImGui::Button("...");  // remove size argument (ImVec2) to auto-resize
//         ImGui::PopID();
//         if (pressed)
//         {
//             selectedFileProperty.clear();
//             showAssets  = true;
//             nodeCurrent = node;
//         }
//         if (showAssets)
//         {
//             if (!selectedFileProperty.empty())
//             {
//                 showAssets = false;
//                 selectedFileProperty.clear();
//                 texturePath = texture->getPath();
//                 nodeCurrent->setTexture(currentLEDir);
//                 texturePath = texture->getPath();
//             };
//         }
//         ImGui::SameLine();
//         dir = texturePath;
//         ImGui::TextWrapped("%s", dir.c_str());
//         ax::extension::ImGuiPresenter::getInstance()->image(node, ImVec2(256, 256));
//     }
// }

// LiveEditor::AxNode* LiveEditor::addAxmolObjects(addMethod met)
//{
//     int func = -1;
//
//     // drawCrossAir();
//
//     if (met == addMethod::New)
//     {
//         for (int i = 0; i < _objects.size(); i++)
//         {
//             if (axmolObjects[i])
//             {
//                 AxNode* axNode = new AxNode;
//
//                 //    axNode->node = objects["ax::Label"].axObjectFunc();  // FunkPtr !!!
//                 if (!axNode->node)
//                 {
//                     AXLOGD("ERROR creating new object");
//                     return nullptr;
//                 }
//                 Vec2 parentPos = _target->getPosition();
//                 if (_selectedAxNode && _selectedAxNode->node)
//                 {
//                     auto parent = _selectedAxNode->node->getParent();
//                     if (parent)
//                     {
//                         parentPos = parent->getPosition();
//                     }
//                 }
//
//                 axNode->shadow = new ax::Node;
//                 axNode->shadow->setColor(axNode->node->getColor());
//                 axNode->shadow->setLocalZOrder(axNode->node->getLocalZOrder());
//                 axNode->shadow->setGlobalZOrder(axNode->node->getGlobalZOrder());
//                 axNode->shadow->setPosition(-2000, -2000);
//                 axNode->shadow->setVisible(false);
//
//                 if (add2Root || !_selectedAxNode)
//                 {
//                     axNode->node->setPosition(200 + AXRANDOM_MINUS1_1() * 20, 200 + AXRANDOM_MINUS1_1() * 20);
//                     _target->addChild(axNode->node);
//                     axNode->parent = _target;
//                 }
//                 else
//                 {
//                     axNode->node->setPosition(Vec2(AXRANDOM_MINUS1_1() * 20, AXRANDOM_MINUS1_1() * 20));
//                     axNode->shadow->setPosition(axNode->node->getPosition());
//                     _selectedAxNode->node->addChild(axNode->node);
//                     //      _selectedAxNode->shadow->addChild(axNode->node);
//                     axNode->parent = _selectedAxNode->node;
//                 }
//
//                 /*      posCrosshair = parentPos - _selectedAxNode->node->getPosition() +
//                                      _selectedAxNode->node->getContentSize() + axNode->node->getContentSize();*/
//
//                 drawCrossAir();
//                 /*              axNodeList.emplace_back(_selectedAxNode);
//                               _nodeListPos++;*/
//             }
//         }
//     }
//     else  // clone
//     {
//         func = 1;
//         //+(CCNode*)cloneCCNode : (CCNode*)source
//         //{
//         //    CCNode* clone = [CCNode node];
//         //    for (CCNode* srcSubnode in source.children)
//         //    {
//
//         //        CCNode* subnode;
//
//         //        if ([srcSubnode isKindOfClass:[CCSprite class]])
//         //        {  // only CCSprites are copied, add other subclasses if you need to
//         //            CCSprite* srcSprite               = (CCSprite*)srcSubnode;
//         //            subnode                           = [CCSprite spriteWithTexture:srcSprite.texture];
//         //            ((CCSprite*)subnode).displayFrame = srcSprite.displayFrame;
//         //        }
//         //        else
//         //        {
//         //            subnode = [self cloneCCNode:srcSubnode];
//         //        }
//
//         //        subnode.rotation    = srcSubnode.rotation;
//         //        subnode.position    = srcSubnode.position;
//         //        subnode.anchorPoint = srcSubnode.anchorPoint;
//         //        subnode.zOrder      = srcSubnode.zOrder;
//         //        [clone addChild:subnode];
//         //    }
//         //    return clone;
//         //}
//     }
//
//     // if (_selectedAxNode->node)
//     //{
//     //     _selectedAxNode->node->setColor(_selectedAxNode->nodeOrginal->getColor());
//     // }
//
//     // Node* node = funcPtr[func](*this, func);  // FunkPtr !!!
//
//     // node->setPosition(Vec2(200, 200));
//     //_target->addChild(node, 1);
//
//     // axNodeList.clear();
//     //  findAxmolObjects(_target);
//     //_nodeListPos = axNodeList.size();
//     //_selectedAxNode->node        = node;
//     //  drawCrossAir();
// }

void LiveEditor::debugViewer()
{
    static bool start = true;

    if (!debugViewLE)
    {
        if (!start && _target)
        {
            // just turned off: remove the debug name labels added below
            ax::Vector<Node*> toRemove;
            for (auto child : _target->getChildren())
            {
                if (child->getName() == "LIVE::EDITOR")
                    toRemove.pushBack(child);
            }
            for (auto child : toRemove)
                child->removeFromParentAndCleanup(true);
        }
        start = true;
        return;
    }
    if (start)
    {
        start = false;

        for (auto axNode : axNodeList)
        {
            std::string name      = axNode->node->getName().data();
            ax::Label* debugLabel = ax::Label::createWithTTF(name, "fonts/Marker Felt.ttf", 10);
            if (debugLabel)
            {
                auto parent = axNode->node->getParent();
                debugLabel->setName("LIVE::EDITOR");
                auto pos = axNode->node->getPosition();
                debugLabel->setColor(Color32(grid.color));
                if (parent)
                {
                    debugLabel->setPosition(parent->convertToNodeSpace(pos));
                }

                _target->addChild(debugLabel, 99999);
            }
        }
    }
}

void LiveEditor::drawGrid()
{
    if (grid.visible)
    {
        if (!_drawNodeGrid)
        {
            _drawNodeGrid = DrawNode::create();
            _drawNodeGrid->setName("LIVE::EDITOR::DRAWNODEGRID");
            _drawNodeGrid->setPosition(Vec2(0, 0));
            _target->addChild(_drawNodeGrid, grid.globalZOrder);
        }
        _drawNodeGrid->clear();
        _drawNodeGrid->setGlobalZOrder(grid.globalZOrder);

        auto safeArea = _director->getSafeAreaRect();
        Rect gridR    = Rect(safeArea);

        float gridX = grid.size.x;
        float gridY = grid.size.y;

        // Orthogonal
        for (int x = gridR.getMinX() + grid.start.x; x <= gridR.getMaxX();)
        {
            _drawNodeGrid->drawLine(ax::Vec2(x, gridR.getMinY() + grid.start.y), ax::Vec2(x, _visibleSize.y),
                                    grid.color);
            x += gridX;
        }
        for (int y = gridR.getMinY() + grid.start.y; y <= gridR.getMaxY();)
        {
            _drawNodeGrid->drawLine(ax::Vec2(gridR.getMinX() + grid.start.x, y), ax::Vec2(_visibleSize.x, y),
                                    grid.color);
            y += gridY;
        }
        // Isometric
        // Hexagonal
        // Triagonal
    }
    else
    {
        if (_drawNodeGrid)
        {
            _drawNodeGrid->clear();
        }
    }
}

void LiveEditor::drawCrossAir()
{
    static Vec2 sss = Vec2(50, 50);

    if (_selectedAxNode && _selectedAxNode->node)
    {
        _drawNodeCrosshair->clear();
        if (grid.cross)
        {
            Vec2 pos = posCrosshair;

            Color rotateColor = Color::blue;
            Color scaleColor  = Color::yellow;
            Color moveXColor  = Color::red;
            Color moveYColor  = Color::green;

            // if (rotateOnly)
            //{
            //     rotateColor = Color::white;
            // }
            // if (scaleOnly)
            //{
            //     scaleColor = Color::white;
            // }
            // if (moveXonly)
            //{
            //     moveXColor = Color::white;
            // }
            // if (moveYonly)
            //{
            //     moveYColor = Color::white;
            // }
            //        AXLOGD("=====   drawCrossAir():  {} {}", pos.x, pos.y);
            _drawNodeCrosshair->drawLine(Vec2(pos.x + 10, pos.y), Vec2(pos.x + sss.x, pos.y), moveXColor, 2.0f);
            _drawNodeCrosshair->drawLine(Vec2(pos.x - sss.x, pos.y), Vec2(pos.x - 10, pos.y), rotateColor, 2.0f);
            _drawNodeCrosshair->drawLine(Vec2(pos.x, pos.y + 10), Vec2(pos.x, pos.y + sss.y), moveYColor, 2.0f);
            _drawNodeCrosshair->drawLine(Vec2(pos.x, pos.y - sss.y), Vec2(pos.x, pos.y - 10), scaleColor, 2.0f);
        }
    }
}

void LiveEditor::onKeyPressed(KeyboardEvent* event)
{
    KeyboardEvent::KeyCode code = event->getKeyCode();
    switch (code)
    {
    case ax::EventKeyboard::KeyCode::KEY_CTRL:
    case ax::EventKeyboard::KeyCode::KEY_R:
    {
        rotateOnly = true;
        break;
    }
    case ax::EventKeyboard::KeyCode::KEY_ALT:
    case ax::EventKeyboard::KeyCode::KEY_S:
    {
        scaleOnly = true;
        break;
    }
    case ax::EventKeyboard::KeyCode::KEY_KP_MINUS:
    {
        keyMINUSisPressed = true;
        if (_selectedAxNode && _selectedAxNode->node)
        {
            if (logActions)
                AXLOGD("LiveEditor::KEY_KP_MINUS (zOrder-): '{}'", _selectedAxNode->node->getName().data());
            _selectedAxNode->node->setLocalZOrder(_selectedAxNode->node->getLocalZOrder() - 1);
            keyMINUSisPressed = false;
        }
        break;
    }

    case ax::EventKeyboard::KeyCode::KEY_INSERT:
    {
        keyINSERTisPressed = true;
        if (_selectedAxNode && _selectedAxNode->node)
        {
            if (logActions)
                AXLOGD("LiveEditor::KEY_INSERT (Clone): '{}'", _selectedAxNode->node->getName().data());
            CloneNode();
            keyINSERTisPressed = false;
        }
        break;
    }

    case ax::EventKeyboard::KeyCode::KEY_DELETE:
    case ax::EventKeyboard::KeyCode::KEY_D:
    {
        keyDELETEisPressed = true;

        if (logActions && _selectedAxNode && _selectedAxNode->node)
            AXLOGD("LiveEditor::KEY_DELETE: '{}'", _selectedAxNode->node->getName().data());
        DeleteNode();

        keyDELETEisPressed = false;

        break;
    }
    case ax::EventKeyboard::KeyCode::KEY_KP_PLUS:
    {
        keyPLUSisPressed = true;
        if (_selectedAxNode && _selectedAxNode->node)
        {
            if (logActions)
                AXLOGD("LiveEditor::KEY_KP_PLUS (zOrder+): '{}'", _selectedAxNode->node->getName().data());
            _selectedAxNode->node->setLocalZOrder(_selectedAxNode->node->getLocalZOrder() + 1);
            keyPLUSisPressed = false;
        }
        break;
    }
    case ax::EventKeyboard::KeyCode::KEY_SPACE:
    {
        keySPACEisPressed = true;

        //  find the first object behind the mousepointer
        for (auto&& aAxNode : axNodeList)
        {

            Rect rect = aAxNode->node->getBoundingBox();
            if (rect.origin.x == 0 || rect.size.width > _windowSize.width - 5)
            {
                //           AXLOGD("containsPoint: Out of the checked box)");
                continue;
            }

            if (rect.containsPoint(mousePosition))
            {
                //_drawNode->clear();
                //_drawNode->drawRect(rect._origin, rect._origin + rect.size, Color::green);
                if (logActions)
                    AXLOGD("LiveEditor::KEY_SPACE (select): '{}'", aAxNode->node->getName().data());
                _selectedAxNode = aAxNode;
                posCrosshair    = _selectedAxNode->node->getPosition();
                drawCrossAir();
                break;
            }
        }
        if (_selectedAxNode && _selectedAxNode->node)
        {
            //_selectedAxNode->node->setLocalZOrder(_selectedAxNode->node->getLocalZOrder() + 1);
            keySPACEisPressed = false;
        }
        break;
    }
    default:
        break;
    }
}

void LiveEditor::onKeyReleased(KeyboardEvent* event)
{
    KeyboardEvent::KeyCode code = event->getKeyCode();
    //   AXLOGD("onKeyReleased, keycode: {}", static_cast<int>(code));
    switch (code)
    {
    case ax::EventKeyboard::KeyCode::KEY_NONE:
        break;
    case ax::EventKeyboard::KeyCode::KEY_PAUSE:
        break;
    case ax::EventKeyboard::KeyCode::KEY_SCROLL_LOCK:
        break;
    case ax::EventKeyboard::KeyCode::KEY_PRINT:
        break;
    case ax::EventKeyboard::KeyCode::KEY_SYSREQ:
        break;
    case ax::EventKeyboard::KeyCode::KEY_BREAK:
        break;
    case ax::EventKeyboard::KeyCode::KEY_ESCAPE:
        break;
    // case ax::EventKeyboard::KeyCode::KEY_BACK:
    //     break;
    case ax::EventKeyboard::KeyCode::KEY_BACKSPACE:
        break;
    case ax::EventKeyboard::KeyCode::KEY_TAB:

        break;
    case ax::EventKeyboard::KeyCode::KEY_BACK_TAB:
        break;
    case ax::EventKeyboard::KeyCode::KEY_RETURN:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPS_LOCK:
        break;
    case ax::EventKeyboard::KeyCode::KEY_SHIFT:
    {
        // Not every node type gets a shadow (it's only created for nodes needing the drag-shadow
        // diffing mechanism), so fall back to the node's own visibility when there is none,
        // instead of dereferencing a null shadow.
        if (_selectedAxNode && _selectedAxNode->node)
        {
            bool visible = _selectedAxNode->shadow ? _selectedAxNode->shadow->isVisible()
                                                     : _selectedAxNode->node->isVisible();
            _selectedAxNode->node->runAction(Blink::create(1.0f, 5));
            _selectedAxNode->node->setVisible(visible);
        }

        // AXLOGD("KeyCode::KEY_SHIFT {} axNodeList.size: {}", _nodeListPos, axNodeList.size());

        // if (axNodeList.size() < 1)
        //{
        //     return;
        // }
        //_nodeListPos++;
        // if (_nodeListPos > axNodeList.size())
        //     _nodeListPos = 1;

        // if (_nodeListPos < 1)
        //     _nodeListPos = axNodeList.size();

        // if (axNodeList.size())
        //{
        //     _selectedAxNode = axNodeList[_nodeListPos - 1];
        //     if (_selectedAxNode)
        //     {
        //         drawCrossAir(_selectedAxNode->node->getPosition(), true);
        //     }
        // }
    }

    break;
    // case ax::EventKeyboard::KeyCode::KEY_LEFT_SHIFT:
    //     break;
    case ax::EventKeyboard::KeyCode::KEY_RIGHT_SHIFT:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CTRL:
    case ax::EventKeyboard::KeyCode::KEY_R:
    {
        rotateOnly = false;

        // for (auto&& ll : axNodeList)
        //{
        //     if (ll)
        //     {
        //         auto tmpVisible = ll->node->isVisible();
        //         if (ll->hitTest(mousePosition))
        //         {
        //             ll->node->runAction(Blink::create(1.0f, 5));
        //         }
        //         ll->node->setVisible(tmpVisible);
        //     }
        // }

        // extract the sprite
        //if (spritePath.active)
        //{
        //    auto parent        = spritePath.drawNode->getParent();
        //    std::string typeID = typeid(*parent).name() + 6;
        //    if (typeID == "ax::Sprite")
        //    {
        //        auto axObject = (ax::Sprite*)parent;

        //        //  Rect rect = { 3000, 3000, -100, -100 };
        //        Vec2 min = {3000, 3000};
        //        Vec2 max = {-3000, -3000};
        //        for (auto&& p : spritePath.points)
        //        {
        //            if (min.x > MIN(min.x, p.x))
        //            {
        //                min.x = p.x;
        //            }
        //            if (min.y > MIN(min.y, p.y))
        //            {
        //                min.y = p.y;
        //            }
        //            if (max.x < MAX(max.x, p.x))
        //            {
        //                max.x = p.x;
        //            }
        //            if (max.y < MAX(max.y, p.y))
        //            {
        //                max.y = p.y;
        //            }
        //        }
        //        float scale = axObject->getScale();

        //        Rect rect = {min * scale, (max * scale - min * scale)};
        //        //          AXLOGD("RECT: {} {} {} {}", rect.getMinX(), rect.getMinY(), rect.getMaxX(),
        //        //          rect.getMaxY());
        //        auto mySprite = Sprite::createWithTexture(axObject->getTexture(), rect);
        //        mySprite->setPosition(Vec2(200, 200));
        //        _target->addChild(mySprite, 1);
        //    }
        //}
    }

    // AXLOGD("KeyCode::KEY_CTRL {} axNodeList.size: {}", _nodeListPos, axNodeList.size());
    // if (axNodeList.size() < 1)
    //{
    //     return;
    // }
    //_nodeListPos--;
    // if (_nodeListPos > axNodeList.size())
    //     _nodeListPos = axNodeList.size();

    // if (_nodeListPos < 1)
    //     _nodeListPos = 1;

    // if (axNodeList.size())
    //{
    //     _selectedAxNode = axNodeList[_nodeListPos - 1];
    //     if (_selectedAxNode)
    //     {
    //         drawCrossAir(_selectedAxNode->node->getPosition(), true);
    //     }
    // }
    break;
    // case ax::EventKeyboard::KeyCode::KEY_LEFT_CTRL:
    //     break;
    case ax::EventKeyboard::KeyCode::KEY_RIGHT_CTRL:
        break;
    case ax::EventKeyboard::KeyCode::KEY_ALT:
    case ax::EventKeyboard::KeyCode::KEY_S:
    {
        scaleOnly = false;

        // find nearest control point
        //if (bezierPath.active)
        //{
        //    if (bezierPath.arraySelectedIndex > -1)
        //    {
        //        bezierPath.arraySelectedIndex = -1;
        //    }
        //    else
        //    {
        //        bezierPath.arraySelectedIndex = -1;
        //        int i                         = 0;
        //        float oldDistance             = 2000.0f;
        //        float minDistance;
        //        float distance;
        //        for (int i = 0; i < bezierPath.points.size(); i++)
        //        {
        //            distance = bezierPath.points[i].getDistanceSq(mousePosition);
        //            if (distance < oldDistance)
        //            {
        //                oldDistance                   = distance;
        //                bezierPath.arraySelectedIndex = i;
        //            }
        //        }
        //        if (bezierPath.arraySelectedIndex > -1)
        //        {
        //            int boxSize = 5;
        //            bezierPath.drawNodeCP->drawRect(
        //                ax::Vec2(bezierPath.points[bezierPath.arraySelectedIndex].x - boxSize,
        //                         bezierPath.points[bezierPath.arraySelectedIndex].y - boxSize),
        //                ax::Vec2(bezierPath.points[bezierPath.arraySelectedIndex].x + boxSize,
        //                         bezierPath.points[bezierPath.arraySelectedIndex].y + boxSize),
        //                ax::Color::red, 5.0f);
        //        }
        //    }
        //}

        // find nearest control point
        //if (spritePath.active)
        //{
        //    if (spritePath.arraySelectedIndex > -1)
        //    {
        //        spritePath.arraySelectedIndex = -1;
        //    }
        //    else
        //    {
        //        spritePath.arraySelectedIndex = -1;
        //        int i                         = 0;
        //        float oldDistance             = 2000.0f;
        //        float minDistance;
        //        float distance;
        //        for (int i = 0; i < spritePath.points.size(); i++)
        //        {
        //            distance = spritePath.points[i].getDistanceSq(mousePosition);
        //            if (distance < oldDistance)
        //            {
        //                oldDistance                   = distance;
        //                spritePath.arraySelectedIndex = i;
        //            }
        //        }
        //        if (spritePath.arraySelectedIndex > -1)
        //        {
        //            int boxSize = 5;
        //            spritePath.drawNodeCP->drawRect(
        //                ax::Vec2(spritePath.points[spritePath.arraySelectedIndex].x - boxSize,
        //                         spritePath.points[spritePath.arraySelectedIndex].y - boxSize),
        //                ax::Vec2(spritePath.points[spritePath.arraySelectedIndex].x + boxSize,
        //                         spritePath.points[spritePath.arraySelectedIndex].y + boxSize),
        //                ax::Color::red, 5.0f);
        //        }
        //    }
        //}
    }

    break;
    // case ax::EventKeyboard::KeyCode::KEY_LEFT_ALT:
    //     break;
    case ax::EventKeyboard::KeyCode::KEY_RIGHT_ALT:
        break;
    case ax::EventKeyboard::KeyCode::KEY_MENU:
        break;
    case ax::EventKeyboard::KeyCode::KEY_HYPER:
        break;
    case ax::EventKeyboard::KeyCode::KEY_INSERT:

        //if (bezierPath.arraySelectedIndex > -1)
        //{
        //    bezierPath.points.insert(bezierPath.points.begin() + bezierPath.arraySelectedIndex, mousePosition);
        //    bezierPath.update();
        //}

        //if (spritePath.arraySelectedIndex > -1)
        //{
        //    spritePath.points.insert(spritePath.points.begin() + spritePath.arraySelectedIndex, mousePosition);
        //    spritePath.update();
        //}
        break;
    case ax::EventKeyboard::KeyCode::KEY_HOME:
        break;
    case ax::EventKeyboard::KeyCode::KEY_PG_UP:
        break;
    case ax::EventKeyboard::KeyCode::KEY_DELETE:
    {
        //if (bezierPath.arraySelectedIndex > -1)
        //{
        //    bezierPath.points.erase(bezierPath.points.begin() + bezierPath.arraySelectedIndex);
        //    bezierPath.arraySelectedIndex = -1;
        //    bezierPath.update();
        //}

        //if (spritePath.arraySelectedIndex > -1)
        //{
        //    spritePath.points.erase(spritePath.points.begin() + spritePath.arraySelectedIndex);
        //    spritePath.arraySelectedIndex = -1;
        //    spritePath.update();
        //}

        break;
    }
    case ax::EventKeyboard::KeyCode::KEY_END:
        break;
    case ax::EventKeyboard::KeyCode::KEY_PG_DOWN:
        break;
    case ax::EventKeyboard::KeyCode::KEY_LEFT_ARROW:
        if (_selectedAxNode)
        {
            float rot = _selectedAxNode->node->getRotation();
            rot--;
            _selectedAxNode->node->setRotation(rot);
        }
        break;
    case ax::EventKeyboard::KeyCode::KEY_RIGHT_ARROW:
    {
        if (_selectedAxNode)
        {
            float rot = _selectedAxNode->node->getRotation();
            rot++;
            _selectedAxNode->node->setRotation(rot);
        }
    }

    break;
    case ax::EventKeyboard::KeyCode::KEY_UP_ARROW:
        if (_selectedAxNode)
        {
            float scale = _selectedAxNode->node->getScale();
            scale += 0.1f;
            _selectedAxNode->node->setScale(scale);
        }
        break;
    case ax::EventKeyboard::KeyCode::KEY_DOWN_ARROW:
        if (_selectedAxNode)
        {
            float scale = _selectedAxNode->node->getScale();
            scale -= 0.1f;
            _selectedAxNode->node->setScale(scale);
        }
        break;
    case ax::EventKeyboard::KeyCode::KEY_NUM_LOCK:
        break;
    case ax::EventKeyboard::KeyCode::KEY_KP_PLUS:
        break;
    case ax::EventKeyboard::KeyCode::KEY_KP_MINUS:
        break;
    case ax::EventKeyboard::KeyCode::KEY_KP_MULTIPLY:
        break;
    case ax::EventKeyboard::KeyCode::KEY_KP_DIVIDE:
        break;
    case ax::EventKeyboard::KeyCode::KEY_KP_ENTER:
        break;
    case ax::EventKeyboard::KeyCode::KEY_KP_HOME:
        break;
    case ax::EventKeyboard::KeyCode::KEY_KP_UP:
        break;
    case ax::EventKeyboard::KeyCode::KEY_KP_PG_UP:
        break;
    case ax::EventKeyboard::KeyCode::KEY_KP_LEFT:
        break;
    case ax::EventKeyboard::KeyCode::KEY_KP_FIVE:
        break;
    case ax::EventKeyboard::KeyCode::KEY_KP_RIGHT:
        break;
    case ax::EventKeyboard::KeyCode::KEY_KP_END:
        break;
    case ax::EventKeyboard::KeyCode::KEY_KP_DOWN:
        break;
    case ax::EventKeyboard::KeyCode::KEY_KP_PG_DOWN:
        break;
    case ax::EventKeyboard::KeyCode::KEY_KP_INSERT:
        break;
    case ax::EventKeyboard::KeyCode::KEY_KP_DELETE:
        break;
    case ax::EventKeyboard::KeyCode::KEY_F1:
        break;
    case ax::EventKeyboard::KeyCode::KEY_F2:
        break;
    case ax::EventKeyboard::KeyCode::KEY_F3:
        break;
    case ax::EventKeyboard::KeyCode::KEY_F4:
        break;
    case ax::EventKeyboard::KeyCode::KEY_F5:
        break;
    case ax::EventKeyboard::KeyCode::KEY_F6:
        break;
    case ax::EventKeyboard::KeyCode::KEY_F7:
        break;
    case ax::EventKeyboard::KeyCode::KEY_F8:
        break;
    case ax::EventKeyboard::KeyCode::KEY_F9:
        break;
    case ax::EventKeyboard::KeyCode::KEY_F10:
        break;
    case ax::EventKeyboard::KeyCode::KEY_F11:
        break;
    case ax::EventKeyboard::KeyCode::KEY_F12:
        break;
    case ax::EventKeyboard::KeyCode::KEY_SPACE:
        break;
    case ax::EventKeyboard::KeyCode::KEY_EXCLAM:
        break;
    case ax::EventKeyboard::KeyCode::KEY_QUOTE:
        break;
    case ax::EventKeyboard::KeyCode::KEY_NUMBER:
        break;
    case ax::EventKeyboard::KeyCode::KEY_DOLLAR:
        break;
    case ax::EventKeyboard::KeyCode::KEY_PERCENT:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CIRCUMFLEX:
        break;
    case ax::EventKeyboard::KeyCode::KEY_AMPERSAND:
        break;
    case ax::EventKeyboard::KeyCode::KEY_APOSTROPHE:
        break;
    case ax::EventKeyboard::KeyCode::KEY_LEFT_PARENTHESIS:
        break;
    case ax::EventKeyboard::KeyCode::KEY_RIGHT_PARENTHESIS:
        break;
    case ax::EventKeyboard::KeyCode::KEY_ASTERISK:
        break;
    case ax::EventKeyboard::KeyCode::KEY_PLUS:
        break;
    case ax::EventKeyboard::KeyCode::KEY_COMMA:
        break;
    case ax::EventKeyboard::KeyCode::KEY_MINUS:
        break;
    case ax::EventKeyboard::KeyCode::KEY_PERIOD:
        break;
    case ax::EventKeyboard::KeyCode::KEY_SLASH:
        break;
    case ax::EventKeyboard::KeyCode::KEY_0:
        break;
    case ax::EventKeyboard::KeyCode::KEY_1:
        break;
    case ax::EventKeyboard::KeyCode::KEY_2:
        break;
    case ax::EventKeyboard::KeyCode::KEY_3:
        break;
    case ax::EventKeyboard::KeyCode::KEY_4:
        break;
    case ax::EventKeyboard::KeyCode::KEY_5:
        break;
    case ax::EventKeyboard::KeyCode::KEY_6:
        break;
    case ax::EventKeyboard::KeyCode::KEY_7:
        break;
    case ax::EventKeyboard::KeyCode::KEY_8:
        break;
    case ax::EventKeyboard::KeyCode::KEY_9:
        break;
    case ax::EventKeyboard::KeyCode::KEY_COLON:
        break;
    case ax::EventKeyboard::KeyCode::KEY_SEMICOLON:
        break;
    case ax::EventKeyboard::KeyCode::KEY_LESS_THAN:
        break;
    case ax::EventKeyboard::KeyCode::KEY_EQUAL:
        break;
    case ax::EventKeyboard::KeyCode::KEY_GREATER_THAN:
        break;
    case ax::EventKeyboard::KeyCode::KEY_QUESTION:
        break;
    case ax::EventKeyboard::KeyCode::KEY_AT:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_A:

        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_B:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_C:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_D:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_E:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_F:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_G:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_H:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_I:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_J:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_K:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_L:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_M:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_N:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_O:

        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_P:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_Q:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_R:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_S:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_T:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_U:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_V:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_W:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_X:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_Y:
        break;
    case ax::EventKeyboard::KeyCode::KEY_CAPITAL_Z:
        break;
    case ax::EventKeyboard::KeyCode::KEY_LEFT_BRACKET:
        break;
    case ax::EventKeyboard::KeyCode::KEY_BACK_SLASH:
        break;
    case ax::EventKeyboard::KeyCode::KEY_RIGHT_BRACKET:
        break;
    case ax::EventKeyboard::KeyCode::KEY_UNDERSCORE:
        break;
    case ax::EventKeyboard::KeyCode::KEY_GRAVE:
        break;
    case ax::EventKeyboard::KeyCode::KEY_A:
    {

        // jump
        // roar
        // walk
        // gun-grab
        // gun-holster
        // std::string move[] = {"jump", "roar", "walk"};

        //if (spineSkeletonAnimation)
        //{
        //    auto anim = spineSkeletonAnimation->getSkeleton()->getData()->getAnimations();
        //    for (int i = 0; i < anim.size(); i++)
        //    {
        //        spine::String a = anim[i]->getName();
        //        //            AXLOGD("{}", a.buffer());
        //    }

        //    static int step = 0;

        //    if (step >= anim.size())
        //    {
        //        step = 0;
        //    }
        //    std::string move = anim[step]->getName().buffer();
        //    if (!move.empty())
        //    {
        //        auto node  = spineSkeletonAnimation->getChildByName("LIVE::EDITOR::LABEL");
        //        auto label = (ax::Label*)node;
        //        label->setString(move);

        //        spineSkeletonAnimation->addAnimation(0, move, true);
        //    }
        //    step++;
        //}

        // skeletonNode->setAnimation(0, "walk", true);
        // skeletonNode->addAnimation(0, "jump", true, RandomHelper::random_int(0, 300) / 100.0f);
        // skeletonNode->addAnimation(0, "run", true);
        break;
    }
    case ax::EventKeyboard::KeyCode::KEY_B:
    {
        // Size widgetSize = Vec2(200, 200);  //_widget->getContentSize();

        // Button* button = ax::ui::Button::create("ccs-res/hd/cocosui/animationbuttonnormal.png",
        //                                         "ccs-res/hd/cocosui/animationbuttonpressed.png");
        // AXLOGD("content size should be greater than 0:  width = {}, height = {}",
        // button->getContentSize().width,
        //        button->getContentSize().height);
        // button->setPosition(Vec2(widgetSize.width / 2.0f, widgetSize.height / 2.0f));
        ////  button->addTouchEventListener(AX_CALLBACK_2(MainScene::touchEvent, this));
        // button->addTouchEventListener([=](Object* sender, Widget::TouchEventType type) {
        //     if (type == Widget::TouchEventType::ENDED)
        //     {
        //         if ((int)button->getContentSize().width == 280)
        //         {
        //             button->setContentSize(Size(380.0f, 100.0f));
        //         }
        //         else
        //         {
        //             button->setContentSize(Size(280.0f, 150.0f));
        //         }
        //     }
        // });
        // button->setZoomScale(0.4f);
        // button->setPressedActionEnabled(true);
        //_target->addChild(button);
        // button->setOpacity(100);
        // axNodeList.clear();
        // drawTreeRecursive(_target);
        //_nodeListPos = axNodeList.size() - 1;
        break;
    }
    case ax::EventKeyboard::KeyCode::KEY_C:
        break;
    case ax::EventKeyboard::KeyCode::KEY_D:
        break;
    case ax::EventKeyboard::KeyCode::KEY_E:
        break;
    case ax::EventKeyboard::KeyCode::KEY_F:

        break;
    case ax::EventKeyboard::KeyCode::KEY_G:
        break;
    case ax::EventKeyboard::KeyCode::KEY_H:
        break;
    case ax::EventKeyboard::KeyCode::KEY_I:
        break;
    case ax::EventKeyboard::KeyCode::KEY_J:
        break;
    case ax::EventKeyboard::KeyCode::KEY_K:
        break;
    case ax::EventKeyboard::KeyCode::KEY_L:
    {
        // static int nr   = 1;
        // std::string str = std::format("Label_{}", nr);
        // auto label      = Label::createWithTTF(str, "fonts/Marker Felt.ttf", 24);
        // label->setPosition(Vec2(200, 200));
        //_target->addChild(label, 1);
        // axNodeList.clear();
        // drawTreeRecursive(_target);
        //_nodeListPos = axNodeList.size() - 1;
        // nr++;
        break;
    }
    case ax::EventKeyboard::KeyCode::KEY_M:
        break;
    case ax::EventKeyboard::KeyCode::KEY_N:
        break;
    case ax::EventKeyboard::KeyCode::KEY_O:
        break;
    case ax::EventKeyboard::KeyCode::KEY_P:
        break;
    case ax::EventKeyboard::KeyCode::KEY_Q:
        break;
        // case ax::EventKeyboard::KeyCode::KEY_R:
        //     break;
        // case ax::EventKeyboard::KeyCode::KEY_S:
        //     //{
        //     //    static int nr = 1;
        //     //    auto sprite   = Sprite::create("HelloWorld.png"sv);
        //     //    sprite->setPosition(Vec2(300, 300));
        //     //    _target->addChild(sprite, 0);
        //     //    axNodeList.clear();
        //     //    drawTreeRecursive(_target);
        //     //    _nodeListPos = axNodeList.size() - 1;
        //     //    nr++;
        //     //    break;
        //     //}

    case ax::EventKeyboard::KeyCode::KEY_T:
        break;
    case ax::EventKeyboard::KeyCode::KEY_U:
        break;
    case ax::EventKeyboard::KeyCode::KEY_V:
        break;
    case ax::EventKeyboard::KeyCode::KEY_W:
        break;
    case ax::EventKeyboard::KeyCode::KEY_X:
        break;
    case ax::EventKeyboard::KeyCode::KEY_Y:
        break;
    case ax::EventKeyboard::KeyCode::KEY_Z:
        break;
    case ax::EventKeyboard::KeyCode::KEY_LEFT_BRACE:
        break;
    case ax::EventKeyboard::KeyCode::KEY_BAR:
        break;
    case ax::EventKeyboard::KeyCode::KEY_RIGHT_BRACE:
        break;
    case ax::EventKeyboard::KeyCode::KEY_TILDE:
        break;
    case ax::EventKeyboard::KeyCode::KEY_EURO:
        break;
    case ax::EventKeyboard::KeyCode::KEY_POUND:
        break;
    case ax::EventKeyboard::KeyCode::KEY_YEN:
        break;
    case ax::EventKeyboard::KeyCode::KEY_MIDDLE_DOT:
        break;
    case ax::EventKeyboard::KeyCode::KEY_SEARCH:
        break;
    case ax::EventKeyboard::KeyCode::KEY_DPAD_LEFT:
        break;
    case ax::EventKeyboard::KeyCode::KEY_DPAD_RIGHT:
        break;
    case ax::EventKeyboard::KeyCode::KEY_DPAD_UP:
        break;
    case ax::EventKeyboard::KeyCode::KEY_DPAD_DOWN:
        break;
    case ax::EventKeyboard::KeyCode::KEY_DPAD_CENTER:
        break;
    case ax::EventKeyboard::KeyCode::KEY_ENTER:
        break;
    case ax::EventKeyboard::KeyCode::KEY_PLAY:
        break;
    default:
        break;
    }
}

NS_AX_EXT_END
