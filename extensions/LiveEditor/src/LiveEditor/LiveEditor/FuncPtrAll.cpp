#include "LiveEditor/LiveEditor.h"
#include "FuncPtrsAll.h"
#include "PropertyTemplate.h"

#include "imgui_internal.h"
#include "ImGuiPresenter.h"

#include <algorithm>

extern std::string selectedFileProperty;

using myFunPtr = std::function<void(ax::extension::LiveEditor&, AxNode*)>;
struct objectsStruct
{
    myFunPtr axObjectFunc;
    myFunPtr axObjectPrint;
    myFunPtr axObjectSettings;
    myFunPtr axObjectProperties;
};

static const char logo[]         = "_LiveEditor/LiveEditorLogo.png";
static const char placeholder[]  = "_LiveEditor/placeholder.png";
static const char placeholder1[] = "_LiveEditor/btn-test-0.png";
static const char placeholder2[] = "_LiveEditor/btn-test-1.png";
static const char placeholder3[] = "_LiveEditor/btn-test-2.png";

static const char button1[] = "_LiveEditor/btn-test-0.png";
static const char button2[] = "_LiveEditor/btn-test-1.png";
static const char button3[] = "_LiveEditor/btn-test-2.png";

static const char radiobutton1[] = "_LiveEditor/radio_button_off.png";
static const char radiobutton2[] = "_LiveEditor/radio_button_on.png";

static const char checkbox1[] = "_LiveEditor/check_box_activ.png";
static const char checkbox2[] = "_LiveEditor/check_box_active_disable.png";
static const char checkbox3[] = "_LiveEditor/check_box_active_press.png";
static const char checkbox4[] = "_LiveEditor/check_box_normal.png";
static const char checkbox5[] = "_LiveEditor/check_box_normal_disable.png";
static const char checkbox6[] = "_LiveEditor/check_box_normal_press.png";

std::vector<std::string> _objects4func = {
    //"`anonymous namespace'::SliderEx",
    //"`anonymous namespace'::TextButton",
    // #  "ax::AmbientLight",
    "ax::AnchoredSprite",
    // "ax::AttachNode",
    "ax::BillBoard",
    "ax::Camera",
    "ax::ClippingNode",
    "ax::ClippingRectangleNode",
    // #   "ax::DirectionLight",
    "ax::DrawNode",
    //"ax::DrawNode3D",
    // #    "ax::FastTMXLayer",
    // #   "ax::FastTMXTiledMap",
    "ax::Label",
    // #    "ax::LabelAtlas",
    // "ax::LabelLetter",
    "ax::Layer",
    "ax::LayerColor",
    "ax::LayerGradient",
    "ax::LayerMultiplex",
    "ax::LayerRadialGradient",
    "ax::Menu",
    "ax::MenuItemFont",
    "ax::MenuItemImage",
    // #   "ax::MenuItemLabel",
    // #   "ax::MenuItemSprite",
    "ax::MenuItemToggle",
    "ax::MeshRenderer",
    // #   "ax::MotionStreak",
    // #  "ax::MotionStreak3D",
    "ax::Node",
    "ax::NodeGrid",
    //"ax::PUParticleSystem3D",
    "ax::ParallaxNode",
    // #   "ax::ParticleBatchNode",
    "ax::ParticleExplosion",
    "ax::ParticleFire",
    "ax::ParticleFireworks",
    "ax::ParticleFlower",
    "ax::ParticleGalaxy",
    "ax::ParticleMeteor",
    "ax::ParticleRain",
    "ax::ParticleSmoke",
    "ax::ParticleSnow",
    "ax::ParticleSpiral",
    "ax::ParticleSun",
    "ax::ParticleSystemQuad",
    //"ax::PhysicsMeshRenderer",
    // #  "ax::PointLight",
    // #  "ax::ProgressTimer",
    // #  "ax::RenderTexture",
    "ax::Scene",
    "ax::Skybox",
    // #  "ax::SpotLight",
    "ax::Sprite",
    // #  "ax::SpriteBatchNode",
    // #  "ax::Terrain",
    "ax::TextFieldTTF",
    // "ax::TileMapAtlas",
    //"ax::extension::ControlSlider",
    //"ax::extension::ControlStepper",
    //"ax::extension::PhysicsDebugNode",
    //"ax::extension::PhysicsSprite",
    //"ax::extension::TableView",
    //"ax::extension::TableViewCell",
    "ax::ui::Button",
    "ax::ui::CheckBox",
    // #   "ax::ui::EditBox",
    "ax::ui::HBox",
    "ax::ui::ImageView",
    "ax::ui::Layout",
    "ax::ui::ListView",
    "ax::ui::LoadingBar",
    "ax::ui::MediaPlayer",
    "ax::ui::PageView",
    "ax::ui::RadioButton",
    "ax::ui::RadioButtonGroup",
    "ax::ui::RichText",
    "ax::ui::Scale9Sprite",
    "ax::ui::ScrollView",
    "ax::ui::Slider",
    "ax::ui::TabControl",
    "ax::ui::Text",
    "ax::ui::TextAtlas",
    "ax::ui::TextBMFont",
    "ax::ui::TextField",
    "ax::ui::VBox",
    "ax::ui::WebView",
    "ax::ui::Widget",
    "spine::SkeletonAnimation",
    "spine::SkeletonRenderer",
};

std::vector<std::string> _objects4print = {
    //"`anonymous namespace'::SliderEx",
    //"`anonymous namespace'::TextButton",
    // #  "ax::AmbientLight",
    "ax::AnchoredSprite",
    // "ax::AttachNode",
    "ax::BillBoard",
    "ax::Camera",
    "ax::ClippingNode",
    "ax::ClippingRectangleNode",
    // #   "ax::DirectionLight",
    "ax::DrawNode",
    //"ax::DrawNode3D",
    // #    "ax::FastTMXLayer",
    // #   "ax::FastTMXTiledMap",
    "ax::Label",
    // #    "ax::LabelAtlas",
    // "ax::LabelLetter",
    "ax::Layer",
    "ax::LayerColor",
    "ax::LayerGradient",
    "ax::LayerMultiplex",
    "ax::LayerRadialGradient",
    "ax::Menu",
    "ax::MenuItemFont",
    "ax::MenuItemImage",
    // #   "ax::MenuItemLabel",
    // #   "ax::MenuItemSprite",
    "ax::MenuItemToggle",
    "ax::MeshRenderer",
    // #   "ax::MotionStreak",
    // #  "ax::MotionStreak3D",
    "ax::Node",
    "ax::NodeGrid",
    //"ax::PUParticleSystem3D",
    "ax::ParallaxNode",
    // #   "ax::ParticleBatchNode",
    "ax::ParticleExplosion",
    "ax::ParticleFire",
    "ax::ParticleFireworks",
    "ax::ParticleFlower",
    "ax::ParticleGalaxy",
    "ax::ParticleMeteor",
    "ax::ParticleRain",
    "ax::ParticleSmoke",
    "ax::ParticleSnow",
    "ax::ParticleSpiral",
    "ax::ParticleSun",
    "ax::ParticleSystemQuad",
    //"ax::PhysicsMeshRenderer",
    // #  "ax::PointLight",
    // #  "ax::ProgressTimer",
    // #  "ax::RenderTexture",
    "ax::Scene",
    "ax::Skybox",
    // #  "ax::SpotLight",
    "ax::Sprite",
    // #  "ax::SpriteBatchNode",
    // #  "ax::Terrain",
    "ax::TextFieldTTF",
    // "ax::TileMapAtlas",
    //"ax::extension::ControlSlider",
    //"ax::extension::ControlStepper",
    //"ax::extension::PhysicsDebugNode",
    //"ax::extension::PhysicsSprite",
    //"ax::extension::TableView",
    //"ax::extension::TableViewCell",
    "ax::ui::Button",
    "ax::ui::CheckBox",
    // #   "ax::ui::EditBox",
    "ax::ui::HBox",
    "ax::ui::ImageView",
    "ax::ui::Layout",
    "ax::ui::ListView",
    "ax::ui::LoadingBar",
    "ax::ui::MediaPlayer",
    "ax::ui::PageView",
    "ax::ui::RadioButton",
    "ax::ui::RadioButtonGroup",
    "ax::ui::RichText",
    "ax::ui::Scale9Sprite",
    "ax::ui::ScrollView",
    "ax::ui::Slider",
    "ax::ui::TabControl",
    "ax::ui::Text",
    "ax::ui::TextAtlas",
    "ax::ui::TextBMFont",
    "ax::ui::TextField",
    "ax::ui::VBox",
    "ax::ui::WebView",
    "ax::ui::Widget",
    "spine::SkeletonAnimation",
    "spine::SkeletonRenderer",
};

std::vector<std::string> _objects = {
    "ax::Scene",
    //   //"`anonymous namespace'::SliderEx",
    //   //"`anonymous namespace'::TextButton",
    //   "ax::AmbientLight",
    //   "ax::AnchoredSprite",
    //   "ax::AttachNode",
    //   "ax::BillBoard",
    //   "ax::Camera",
    //   "ax::ClippingNode",
    //   "ax::ClippingRectangleNode",
    //   "ax::DirectionLight",
    //   "ax::DrawNode",
    // // "ax::DrawNode3D",
    //   "ax::FastTMXLayer",
    //   "ax::FastTMXTiledMap",
    "ax::Label",
    ////   "ax::LabelAtlas",
    //////   "ax::LabelLetter",
    ////   "ax::Layer",
    //   "ax::LayerColor",
    //   "ax::LayerGradient",
    ////   "ax::LayerMultiplex",
    ////   "ax::LayerRadialGradient",
    "ax::Menu",
    //"ax::MenuItemFont",
    //"ax::MenuItemImage",
    //"ax::MenuItemLabel",
    //"ax::MenuItemSprite",
    ////   "ax::MenuItemToggle",
    ////   "ax::MeshRenderer",
    ////   "ax::MotionStreak",
    ////   "ax::MotionStreak3D",
    ////   "ax::Node",
    ////   "ax::NodeGrid",
    //////   "ax::PUParticleSystem3D",
    ////   "ax::ParallaxNode",
    ////   "ax::ParticleBatchNode",
    ////   "ax::ParticleExplosion",
    ////   "ax::ParticleFire",
    ////   "ax::ParticleFireworks",
    ////   "ax::ParticleFlower",
    ////   "ax::ParticleGalaxy",
    ////   "ax::ParticleMeteor",
    ////   "ax::ParticleRain",
    ////   "ax::ParticleSmoke",
    ////   "ax::ParticleSnow",
    ////   "ax::ParticleSpiral",
    ////   "ax::ParticleSun",
    ////   "ax::ParticleSystemQuad",
    ////  // "ax::PhysicsMeshRenderer",
    ////   "ax::PointLight",
    ////   "ax::ProgressTimer",
    ////   "ax::RenderTexture",
    ////   "ax::Scene",
    ////   "ax::Skybox",
    ////   "ax::SpotLight",
    "ax::Sprite",
    ////   "ax::SpriteBatchNode",
    ////   "ax::Terrain",
    ////   "ax::TextFieldTTF",
    ////   "ax::TileMapAtlas",
    ////   //"ax::extension::ControlSlider",
    ////   //"ax::extension::ControlStepper",
    ////   //"ax::extension::PhysicsDebugNode",
    ////   //"ax::extension::PhysicsSprite",
    ////   //"ax::extension::TableView",
    ////   //"ax::extension::TableViewCell",
    //   "ax::ui::Button",
    //   "ax::ui::CheckBox",
    //   "ax::ui::EditBox",
    ////   "ax::ui::HBox",
    ////   "ax::ui::ImageView",
    ////   "ax::ui::Layout",
    ////   "ax::ui::ListView",
    ////   "ax::ui::LoadingBar",
    ////   "ax::ui::MediaPlayer",
    ////   "ax::ui::PageView",
    //   "ax::ui::RadioButton",
    //   "ax::ui::RadioButtonGroup",
    ////   "ax::ui::RichText",
    ////   "ax::ui::Scale9Sprite",
    ////   "ax::ui::ScrollView",
    //   "ax::ui::Slider",
    ////   "ax::ui::TabControl",
    ////   "ax::ui::Text",
    ////   "ax::ui::TextAtlas",
    ////   "ax::ui::TextBMFont",
    ////   "ax::ui::TextField",
    ////   "ax::ui::VBox",
    ////   "ax::ui::WebView",
    //   "ax::ui::Widget",
    ////   "spine::SkeletonAnimation",
    ////   "spine::SkeletonRenderer",
};

std::map<std::string, int> _objects4callback = {
    {"ax::Menu", 0},          {"ax::MenuItemFont", 0},     {"ax::MenuItemImage", 0},
    {"ax::MenuItemLabel", 0}, {"ax::MenuItemSprite", 0},   {"ax::MenuItemToggle", 0},
    {"ax::ui::Button", 0},    {"ax::ui::CheckBox", 0},     {"ax::ui::EditBox", 0},
    {"ax::ui::HBox", 0},      {"ax::ui::ImageView", 0},    {"ax::ui::Layout", 0},
    {"ax::ui::ListView", 0},  {"ax::ui::LoadingBar", 0},   {"ax::ui::MediaPlayer", 0},
    {"ax::ui::PageView", 0},  {"ax::ui::RadioButton", 0},  {"ax::ui::RadioButtonGroup", 0},
    {"ax::ui::RichText", 0},  {"ax::ui::Scale9Sprite", 0}, {"ax::ui::ScrollView", 0},
    {"ax::ui::Slider", 0},    {"ax::ui::TabControl", 0},   {"ax::ui::Text", 0},
    {"ax::ui::TextAtlas", 0}, {"ax::ui::TextBMFont", 0},   {"ax::ui::TextField", 0},
    {"ax::ui::VBox", 0},      {"ax::ui::WebView", 0},      {"ax::ui::Widget", 0},
};

std::map<std::string, objectsStruct> functionMap = {
    {"ax::AmbientLight",
     {&ax::extension::LiveEditor::ax_AmbientLightFunc, &ax::extension::LiveEditor::ax_AmbientLightPrint,
      &ax::extension::LiveEditor::ax_AmbientLightSettings, &ax::extension::LiveEditor::ax_AmbientLightProperties}},
    {"ax::AnchoredSprite",
     {&ax::extension::LiveEditor::ax_AnchoredSpriteFunc, &ax::extension::LiveEditor::ax_AnchoredSpritePrint,
      &ax::extension::LiveEditor::ax_AnchoredSpriteSettings, &ax::extension::LiveEditor::ax_AnchoredSpriteProperties}},
    {"ax::AttachNode",
     {&ax::extension::LiveEditor::ax_AttachNodeFunc, &ax::extension::LiveEditor::ax_AttachNodePrint,
      &ax::extension::LiveEditor::ax_AttachNodeSettings, &ax::extension::LiveEditor::ax_AttachNodeProperties}},
    {"ax::BillBoard",
     {&ax::extension::LiveEditor::ax_BillBoardFunc, &ax::extension::LiveEditor::ax_BillBoardPrint,
      &ax::extension::LiveEditor::ax_BillBoardSettings, &ax::extension::LiveEditor::ax_BillBoardProperties}},
    {"ax::Camera",
     {&ax::extension::LiveEditor::ax_CameraFunc, &ax::extension::LiveEditor::ax_CameraPrint,
      &ax::extension::LiveEditor::ax_CameraSettings, &ax::extension::LiveEditor::ax_CameraProperties}},
    {"ax::ClippingNode",
     {&ax::extension::LiveEditor::ax_ClippingNodeFunc, &ax::extension::LiveEditor::ax_ClippingNodePrint,
      &ax::extension::LiveEditor::ax_ClippingNodeSettings, &ax::extension::LiveEditor::ax_ClippingNodeProperties}},
    {"ax::ClippingRectangleNode",
     {&ax::extension::LiveEditor::ax_ClippingRectangleNodeFunc,
      &ax::extension::LiveEditor::ax_ClippingRectangleNodePrint,
      &ax::extension::LiveEditor::ax_ClippingRectangleNodeSettings,
      &ax::extension::LiveEditor::ax_ClippingRectangleNodeProperties}},
    {"ax::DirectionLight",
     {&ax::extension::LiveEditor::ax_DirectionLightFunc, &ax::extension::LiveEditor::ax_DirectionLightPrint,
      &ax::extension::LiveEditor::ax_DirectionLightSettings, &ax::extension::LiveEditor::ax_DirectionLightProperties}},
    {"ax::DrawNode",
     {&ax::extension::LiveEditor::ax_DrawNodeFunc, &ax::extension::LiveEditor::ax_DrawNodePrint,
      &ax::extension::LiveEditor::ax_DrawNodeSettings, &ax::extension::LiveEditor::ax_DrawNodeProperties}},
    {"ax::FastTMXLayer",
     {&ax::extension::LiveEditor::ax_FastTMXLayerFunc, &ax::extension::LiveEditor::ax_FastTMXLayerPrint,
      &ax::extension::LiveEditor::ax_FastTMXLayerSettings, &ax::extension::LiveEditor::ax_FastTMXLayerProperties}},
    {"ax::FastTMXTiledMap",
     {&ax::extension::LiveEditor::ax_FastTMXTiledMapFunc, &ax::extension::LiveEditor::ax_FastTMXTiledMapPrint,
      &ax::extension::LiveEditor::ax_FastTMXTiledMapSettings,
      &ax::extension::LiveEditor::ax_FastTMXTiledMapProperties}},
    {"ax::Label",
     {&ax::extension::LiveEditor::ax_LabelFunc, &ax::extension::LiveEditor::ax_LabelPrint,
      &ax::extension::LiveEditor::ax_LabelSettings, &ax::extension::LiveEditor::ax_LabelProperties}},
    {"ax::LabelAtlas",
     {&ax::extension::LiveEditor::ax_LabelAtlasFunc, &ax::extension::LiveEditor::ax_LabelAtlasPrint,
      &ax::extension::LiveEditor::ax_LabelAtlasSettings, &ax::extension::LiveEditor::ax_LabelAtlasProperties}},
    {"ax::Layer",
     {&ax::extension::LiveEditor::ax_LayerFunc, &ax::extension::LiveEditor::ax_LayerPrint,
      &ax::extension::LiveEditor::ax_LayerSettings, &ax::extension::LiveEditor::ax_LayerProperties}},
    {"ax::LayerColor",
     {&ax::extension::LiveEditor::ax_LayerColorFunc, &ax::extension::LiveEditor::ax_LayerColorPrint,
      &ax::extension::LiveEditor::ax_LayerColorSettings, &ax::extension::LiveEditor::ax_LayerColorProperties}},
    {"ax::LayerGradient",
     {&ax::extension::LiveEditor::ax_LayerGradientFunc, &ax::extension::LiveEditor::ax_LayerGradientPrint,
      &ax::extension::LiveEditor::ax_LayerGradientSettings, &ax::extension::LiveEditor::ax_LayerGradientProperties}},
    {"ax::LayerMultiplex",
     {&ax::extension::LiveEditor::ax_LayerMultiplexFunc, &ax::extension::LiveEditor::ax_LayerMultiplexPrint,
      &ax::extension::LiveEditor::ax_LayerMultiplexSettings, &ax::extension::LiveEditor::ax_LayerMultiplexProperties}},
    {"ax::LayerRadialGradient",
     {&ax::extension::LiveEditor::ax_LayerRadialGradientFunc, &ax::extension::LiveEditor::ax_LayerRadialGradientPrint,
      &ax::extension::LiveEditor::ax_LayerRadialGradientSettings,
      &ax::extension::LiveEditor::ax_LayerRadialGradientProperties}},
    {"ax::Menu",
     {&ax::extension::LiveEditor::ax_MenuFunc, &ax::extension::LiveEditor::ax_MenuPrint,
      &ax::extension::LiveEditor::ax_MenuSettings, &ax::extension::LiveEditor::ax_MenuProperties}},
    {"ax::MenuItemFont",
     {&ax::extension::LiveEditor::ax_MenuItemFontFunc, &ax::extension::LiveEditor::ax_MenuItemFontPrint,
      &ax::extension::LiveEditor::ax_MenuItemFontSettings, &ax::extension::LiveEditor::ax_MenuItemFontProperties}},
    {"ax::MenuItemImage",
     {&ax::extension::LiveEditor::ax_MenuItemImageFunc, &ax::extension::LiveEditor::ax_MenuItemImagePrint,
      &ax::extension::LiveEditor::ax_MenuItemImageSettings, &ax::extension::LiveEditor::ax_MenuItemImageProperties}},
    {"ax::MenuItemLabel",
     {&ax::extension::LiveEditor::ax_MenuItemLabelFunc, &ax::extension::LiveEditor::ax_MenuItemLabelPrint,
      &ax::extension::LiveEditor::ax_MenuItemLabelSettings, &ax::extension::LiveEditor::ax_MenuItemLabelProperties}},
    {"ax::MenuItemSprite",
     {&ax::extension::LiveEditor::ax_MenuItemSpriteFunc, &ax::extension::LiveEditor::ax_MenuItemSpritePrint,
      &ax::extension::LiveEditor::ax_MenuItemSpriteSettings, &ax::extension::LiveEditor::ax_MenuItemSpriteProperties}},
    {"ax::MenuItemToggle",
     {&ax::extension::LiveEditor::ax_MenuItemToggleFunc, &ax::extension::LiveEditor::ax_MenuItemTogglePrint,
      &ax::extension::LiveEditor::ax_MenuItemToggleSettings, &ax::extension::LiveEditor::ax_MenuItemToggleProperties}},
    {"ax::MeshRenderer",
     {&ax::extension::LiveEditor::ax_MeshRendererFunc, &ax::extension::LiveEditor::ax_MeshRendererPrint,
      &ax::extension::LiveEditor::ax_MeshRendererSettings, &ax::extension::LiveEditor::ax_MeshRendererProperties}},
    {"ax::MotionStreak",
     {&ax::extension::LiveEditor::ax_MotionStreakFunc, &ax::extension::LiveEditor::ax_MotionStreakPrint,
      &ax::extension::LiveEditor::ax_MotionStreakSettings, &ax::extension::LiveEditor::ax_MotionStreakProperties}},
    {"ax::MotionStreak3D",
     {&ax::extension::LiveEditor::ax_MotionStreak3DFunc, &ax::extension::LiveEditor::ax_MotionStreak3DPrint,
      &ax::extension::LiveEditor::ax_MotionStreak3DSettings, &ax::extension::LiveEditor::ax_MotionStreak3DProperties}},
    {"ax::Node",
     {&ax::extension::LiveEditor::ax_NodeFunc, &ax::extension::LiveEditor::ax_NodePrint,
      &ax::extension::LiveEditor::ax_NodeSettings, &ax::extension::LiveEditor::ax_NodeProperties}},
    {"ax::NodeGrid",
     {&ax::extension::LiveEditor::ax_NodeGridFunc, &ax::extension::LiveEditor::ax_NodeGridPrint,
      &ax::extension::LiveEditor::ax_NodeGridSettings, &ax::extension::LiveEditor::ax_NodeGridProperties}},
    {"ax::ParallaxNode",
     {&ax::extension::LiveEditor::ax_ParallaxNodeFunc, &ax::extension::LiveEditor::ax_ParallaxNodePrint,
      &ax::extension::LiveEditor::ax_ParallaxNodeSettings, &ax::extension::LiveEditor::ax_ParallaxNodeProperties}},
    {"ax::ParticleBatchNode",
     {&ax::extension::LiveEditor::ax_ParticleBatchNodeFunc, &ax::extension::LiveEditor::ax_ParticleBatchNodePrint,
      &ax::extension::LiveEditor::ax_ParticleBatchNodeSettings,
      &ax::extension::LiveEditor::ax_ParticleBatchNodeProperties}},
    {"ax::ParticleExplosion",
     {&ax::extension::LiveEditor::ax_ParticleExplosionFunc, &ax::extension::LiveEditor::ax_ParticleExplosionPrint,
      &ax::extension::LiveEditor::ax_ParticleExplosionSettings,
      &ax::extension::LiveEditor::ax_ParticleExplosionProperties}},
    {"ax::ParticleFire",
     {&ax::extension::LiveEditor::ax_ParticleFireFunc, &ax::extension::LiveEditor::ax_ParticleFirePrint,
      &ax::extension::LiveEditor::ax_ParticleFireSettings, &ax::extension::LiveEditor::ax_ParticleFireProperties}},
    {"ax::ParticleFireworks",
     {&ax::extension::LiveEditor::ax_ParticleFireworksFunc, &ax::extension::LiveEditor::ax_ParticleFireworksPrint,
      &ax::extension::LiveEditor::ax_ParticleFireworksSettings,
      &ax::extension::LiveEditor::ax_ParticleFireworksProperties}},
    {"ax::ParticleFlower",
     {&ax::extension::LiveEditor::ax_ParticleFlowerFunc, &ax::extension::LiveEditor::ax_ParticleFlowerPrint,
      &ax::extension::LiveEditor::ax_ParticleFlowerSettings, &ax::extension::LiveEditor::ax_ParticleFlowerProperties}},
    {"ax::ParticleGalaxy",
     {&ax::extension::LiveEditor::ax_ParticleGalaxyFunc, &ax::extension::LiveEditor::ax_ParticleGalaxyPrint,
      &ax::extension::LiveEditor::ax_ParticleGalaxySettings, &ax::extension::LiveEditor::ax_ParticleGalaxyProperties}},
    {"ax::ParticleMeteor",
     {&ax::extension::LiveEditor::ax_ParticleMeteorFunc, &ax::extension::LiveEditor::ax_ParticleMeteorPrint,
      &ax::extension::LiveEditor::ax_ParticleMeteorSettings, &ax::extension::LiveEditor::ax_ParticleMeteorProperties}},
    {"ax::ParticleRain",
     {&ax::extension::LiveEditor::ax_ParticleRainFunc, &ax::extension::LiveEditor::ax_ParticleRainPrint,
      &ax::extension::LiveEditor::ax_ParticleRainSettings, &ax::extension::LiveEditor::ax_ParticleRainProperties}},
    {"ax::ParticleSmoke",
     {&ax::extension::LiveEditor::ax_ParticleSmokeFunc, &ax::extension::LiveEditor::ax_ParticleSmokePrint,
      &ax::extension::LiveEditor::ax_ParticleSmokeSettings, &ax::extension::LiveEditor::ax_ParticleSmokeProperties}},
    {"ax::ParticleSnow",
     {&ax::extension::LiveEditor::ax_ParticleSnowFunc, &ax::extension::LiveEditor::ax_ParticleSnowPrint,
      &ax::extension::LiveEditor::ax_ParticleSnowSettings, &ax::extension::LiveEditor::ax_ParticleSnowProperties}},
    {"ax::ParticleSpiral",
     {&ax::extension::LiveEditor::ax_ParticleSpiralFunc, &ax::extension::LiveEditor::ax_ParticleSpiralPrint,
      &ax::extension::LiveEditor::ax_ParticleSpiralSettings, &ax::extension::LiveEditor::ax_ParticleSpiralProperties}},
    {"ax::ParticleSun",
     {&ax::extension::LiveEditor::ax_ParticleSunFunc, &ax::extension::LiveEditor::ax_ParticleSunPrint,
      &ax::extension::LiveEditor::ax_ParticleSunSettings, &ax::extension::LiveEditor::ax_ParticleSunProperties}},
    {"ax::ParticleSystemQuad",
     {&ax::extension::LiveEditor::ax_ParticleSystemQuadFunc, &ax::extension::LiveEditor::ax_ParticleSystemQuadPrint,
      &ax::extension::LiveEditor::ax_ParticleSystemQuadSettings,
      &ax::extension::LiveEditor::ax_ParticleSystemQuadProperties}},
    {"ax::PointLight",
     {&ax::extension::LiveEditor::ax_PointLightFunc, &ax::extension::LiveEditor::ax_PointLightPrint,
      &ax::extension::LiveEditor::ax_PointLightSettings, &ax::extension::LiveEditor::ax_PointLightProperties}},
    {"ax::ProgressTimer",
     {&ax::extension::LiveEditor::ax_ProgressTimerFunc, &ax::extension::LiveEditor::ax_ProgressTimerPrint,
      &ax::extension::LiveEditor::ax_ProgressTimerSettings, &ax::extension::LiveEditor::ax_ProgressTimerProperties}},
    {"ax::RenderTexture",
     {&ax::extension::LiveEditor::ax_RenderTextureFunc, &ax::extension::LiveEditor::ax_RenderTexturePrint,
      &ax::extension::LiveEditor::ax_RenderTextureSettings, &ax::extension::LiveEditor::ax_RenderTextureProperties}},
    {"ax::Scene",
     {&ax::extension::LiveEditor::ax_SceneFunc, &ax::extension::LiveEditor::ax_ScenePrint,
      &ax::extension::LiveEditor::ax_SceneSettings, &ax::extension::LiveEditor::ax_SceneProperties}},
    {"ax::Skybox",
     {&ax::extension::LiveEditor::ax_SkyboxFunc, &ax::extension::LiveEditor::ax_SkyboxPrint,
      &ax::extension::LiveEditor::ax_SkyboxSettings, &ax::extension::LiveEditor::ax_SkyboxProperties}},
    {"ax::SpotLight",
     {&ax::extension::LiveEditor::ax_SpotLightFunc, &ax::extension::LiveEditor::ax_SpotLightPrint,
      &ax::extension::LiveEditor::ax_SpotLightSettings, &ax::extension::LiveEditor::ax_SpotLightProperties}},
    {"ax::Sprite",
     {&ax::extension::LiveEditor::ax_SpriteFunc, &ax::extension::LiveEditor::ax_SpritePrint,
      &ax::extension::LiveEditor::ax_SpriteSettings, &ax::extension::LiveEditor::ax_SpriteProperties}},
    {"ax::SpriteBatchNode",
     {&ax::extension::LiveEditor::ax_SpriteBatchNodeFunc, &ax::extension::LiveEditor::ax_SpriteBatchNodePrint,
      &ax::extension::LiveEditor::ax_SpriteBatchNodeSettings,
      &ax::extension::LiveEditor::ax_SpriteBatchNodeProperties}},
    {"ax::Terrain",
     {&ax::extension::LiveEditor::ax_TerrainFunc, &ax::extension::LiveEditor::ax_TerrainPrint,
      &ax::extension::LiveEditor::ax_TerrainSettings, &ax::extension::LiveEditor::ax_TerrainProperties}},
    {"ax::TextFieldTTF",
     {&ax::extension::LiveEditor::ax_TextFieldTTFFunc, &ax::extension::LiveEditor::ax_TextFieldTTFPrint,
      &ax::extension::LiveEditor::ax_TextFieldTTFSettings, &ax::extension::LiveEditor::ax_TextFieldTTFProperties}},
    {"ax::TileMapAtlas",
     {&ax::extension::LiveEditor::ax_TileMapAtlasFunc, &ax::extension::LiveEditor::ax_TileMapAtlasPrint,
      &ax::extension::LiveEditor::ax_TileMapAtlasSettings, &ax::extension::LiveEditor::ax_TileMapAtlasProperties}},
    {"ax::ui::Button",
     {&ax::extension::LiveEditor::ax_ui_ButtonFunc, &ax::extension::LiveEditor::ax_ui_ButtonPrint,
      &ax::extension::LiveEditor::ax_ui_ButtonSettings, &ax::extension::LiveEditor::ax_ui_ButtonProperties}},
    {"ax::ui::CheckBox",
     {&ax::extension::LiveEditor::ax_ui_CheckBoxFunc, &ax::extension::LiveEditor::ax_ui_CheckBoxPrint,
      &ax::extension::LiveEditor::ax_ui_CheckBoxSettings, &ax::extension::LiveEditor::ax_ui_CheckBoxProperties}},
    {"ax::ui::EditBox",
     {&ax::extension::LiveEditor::ax_ui_EditBoxFunc, &ax::extension::LiveEditor::ax_ui_EditBoxPrint,
      &ax::extension::LiveEditor::ax_ui_EditBoxSettings, &ax::extension::LiveEditor::ax_ui_EditBoxProperties}},
    {"ax::ui::HBox",
     {&ax::extension::LiveEditor::ax_ui_HBoxFunc, &ax::extension::LiveEditor::ax_ui_HBoxPrint,
      &ax::extension::LiveEditor::ax_ui_HBoxSettings, &ax::extension::LiveEditor::ax_ui_HBoxProperties}},
    {"ax::ui::ImageView",
     {&ax::extension::LiveEditor::ax_ui_ImageViewFunc, &ax::extension::LiveEditor::ax_ui_ImageViewPrint,
      &ax::extension::LiveEditor::ax_ui_ImageViewSettings, &ax::extension::LiveEditor::ax_ui_ImageViewProperties}},
    {"ax::ui::Layout",
     {&ax::extension::LiveEditor::ax_ui_LayoutFunc, &ax::extension::LiveEditor::ax_ui_LayoutPrint,
      &ax::extension::LiveEditor::ax_ui_LayoutSettings, &ax::extension::LiveEditor::ax_ui_LayoutProperties}},
    {"ax::ui::ListView",
     {&ax::extension::LiveEditor::ax_ui_ListViewFunc, &ax::extension::LiveEditor::ax_ui_ListViewPrint,
      &ax::extension::LiveEditor::ax_ui_ListViewSettings, &ax::extension::LiveEditor::ax_ui_ListViewProperties}},
    {"ax::ui::LoadingBar",
     {&ax::extension::LiveEditor::ax_ui_LoadingBarFunc, &ax::extension::LiveEditor::ax_ui_LoadingBarPrint,
      &ax::extension::LiveEditor::ax_ui_LoadingBarSettings, &ax::extension::LiveEditor::ax_ui_LoadingBarProperties}},
    {"ax::ui::MediaPlayer",
     {&ax::extension::LiveEditor::ax_ui_MediaPlayerFunc, &ax::extension::LiveEditor::ax_ui_MediaPlayerPrint,
      &ax::extension::LiveEditor::ax_ui_MediaPlayerSettings, &ax::extension::LiveEditor::ax_ui_MediaPlayerProperties}},
    {"ax::ui::PageView",
     {&ax::extension::LiveEditor::ax_ui_PageViewFunc, &ax::extension::LiveEditor::ax_ui_PageViewPrint,
      &ax::extension::LiveEditor::ax_ui_PageViewSettings, &ax::extension::LiveEditor::ax_ui_PageViewProperties}},
    {"ax::ui::RadioButton",
     {&ax::extension::LiveEditor::ax_ui_RadioButtonFunc, &ax::extension::LiveEditor::ax_ui_RadioButtonPrint,
      &ax::extension::LiveEditor::ax_ui_RadioButtonSettings, &ax::extension::LiveEditor::ax_ui_RadioButtonProperties}},
    {"ax::ui::RadioButtonGroup",
     {&ax::extension::LiveEditor::ax_ui_RadioButtonGroupFunc, &ax::extension::LiveEditor::ax_ui_RadioButtonGroupPrint,
      &ax::extension::LiveEditor::ax_ui_RadioButtonGroupSettings,
      &ax::extension::LiveEditor::ax_ui_RadioButtonGroupProperties}},
    {"ax::ui::RichText",
     {&ax::extension::LiveEditor::ax_ui_RichTextFunc, &ax::extension::LiveEditor::ax_ui_RichTextPrint,
      &ax::extension::LiveEditor::ax_ui_RichTextSettings, &ax::extension::LiveEditor::ax_ui_RichTextProperties}},
    {"ax::ui::Scale9Sprite",
     {&ax::extension::LiveEditor::ax_ui_Scale9SpriteFunc, &ax::extension::LiveEditor::ax_ui_Scale9SpritePrint,
      &ax::extension::LiveEditor::ax_ui_Scale9SpriteSettings,
      &ax::extension::LiveEditor::ax_ui_Scale9SpriteProperties}},
    {"ax::ui::ScrollView",
     {&ax::extension::LiveEditor::ax_ui_ScrollViewFunc, &ax::extension::LiveEditor::ax_ui_ScrollViewPrint,
      &ax::extension::LiveEditor::ax_ui_ScrollViewSettings, &ax::extension::LiveEditor::ax_ui_ScrollViewProperties}},
    {"ax::ui::Slider",
     {&ax::extension::LiveEditor::ax_ui_SliderFunc, &ax::extension::LiveEditor::ax_ui_SliderPrint,
      &ax::extension::LiveEditor::ax_ui_SliderSettings, &ax::extension::LiveEditor::ax_ui_SliderProperties}},
    {"ax::ui::TabControl",
     {&ax::extension::LiveEditor::ax_ui_TabControlFunc, &ax::extension::LiveEditor::ax_ui_TabControlPrint,
      &ax::extension::LiveEditor::ax_ui_TabControlSettings, &ax::extension::LiveEditor::ax_ui_TabControlProperties}},
    {"ax::ui::Text",
     {&ax::extension::LiveEditor::ax_ui_TextFunc, &ax::extension::LiveEditor::ax_ui_TextPrint,
      &ax::extension::LiveEditor::ax_ui_TextSettings, &ax::extension::LiveEditor::ax_ui_TextProperties}},
    {"ax::ui::TextAtlas",
     {&ax::extension::LiveEditor::ax_ui_TextAtlasFunc, &ax::extension::LiveEditor::ax_ui_TextAtlasPrint,
      &ax::extension::LiveEditor::ax_ui_TextAtlasSettings, &ax::extension::LiveEditor::ax_ui_TextAtlasProperties}},
    {"ax::ui::TextBMFont",
     {&ax::extension::LiveEditor::ax_ui_TextBMFontFunc, &ax::extension::LiveEditor::ax_ui_TextBMFontPrint,
      &ax::extension::LiveEditor::ax_ui_TextBMFontSettings, &ax::extension::LiveEditor::ax_ui_TextBMFontProperties}},
    {"ax::ui::TextField",
     {&ax::extension::LiveEditor::ax_ui_TextFieldFunc, &ax::extension::LiveEditor::ax_ui_TextFieldPrint,
      &ax::extension::LiveEditor::ax_ui_TextFieldSettings, &ax::extension::LiveEditor::ax_ui_TextFieldProperties}},
    {"ax::ui::VBox",
     {&ax::extension::LiveEditor::ax_ui_VBoxFunc, &ax::extension::LiveEditor::ax_ui_VBoxPrint,
      &ax::extension::LiveEditor::ax_ui_VBoxSettings, &ax::extension::LiveEditor::ax_ui_VBoxProperties}},
    {"ax::ui::WebView",
     {&ax::extension::LiveEditor::ax_ui_WebViewFunc, &ax::extension::LiveEditor::ax_ui_WebViewPrint,
      &ax::extension::LiveEditor::ax_ui_WebViewSettings, &ax::extension::LiveEditor::ax_ui_WebViewProperties}},
    {"ax::ui::Widget",
     {&ax::extension::LiveEditor::ax_ui_WidgetFunc, &ax::extension::LiveEditor::ax_ui_WidgetPrint,
      &ax::extension::LiveEditor::ax_ui_WidgetSettings, &ax::extension::LiveEditor::ax_ui_WidgetProperties}},
    {"spine::SkeletonAnimation",
     {&ax::extension::LiveEditor::spine_SkeletonAnimationFunc, &ax::extension::LiveEditor::spine_SkeletonAnimationPrint,
      &ax::extension::LiveEditor::spine_SkeletonAnimationSettings,
      &ax::extension::LiveEditor::spine_SkeletonAnimationProperties}},
    {"spine::SkeletonRenderer",
     {&ax::extension::LiveEditor::spine_SkeletonRendererFunc, &ax::extension::LiveEditor::spine_SkeletonRendererPrint,
      &ax::extension::LiveEditor::spine_SkeletonRendererSettings,
      &ax::extension::LiveEditor::spine_SkeletonRendererProperties}},
    {"ax::Scene",
     {&ax::extension::LiveEditor::ax_LabelFunc, &ax::extension::LiveEditor::ax_LabelPrint,
      &ax::extension::LiveEditor::ax_LabelSettings, &ax::extension::LiveEditor::ax_LabelProperties}},
};

void ax::extension::LiveEditor::globalFunc(AxNode* axNode, int iNr) {}
void ax::extension::LiveEditor::globalProperties(AxNode* axNode, int iNr) {}

void ax::extension::LiveEditor::globalPrint(AxNode* axNode, int iNr)
{
    auto node = axNode->node;
    if (!axNode->shadow)
    {
        AXLOGD("{}  axNode->shadow = NULL", __FUNCTION__);
        axNode->shadow = new AxNode;  //->node;
    }
    auto shadow = axNode->shadow;

    std::string nnn = node->getName().data();
    auto name       = nnn;  //.substr(0, 15);

    outCPP.append(fmt::format("{}->setName(\"{}\");\n", name, name));

    //            sprite->setPosition(Vec2(visibleSize.width / 2 + _origin.x, visibleSize.height / 2 +
    //            _origin.y));

    // if (screenMiddle)
    //{
    //     outCPP.append(fmt::format("{}->setPosition(center + Vec2({},{}));\n", name, node->getPosition().x-_center.x,
    //                               node->getPosition().y - _center.y));

    //    /*       outCPP.append(
    //               fmt::format("{}->setPosition(Vec2(visibleSize.width / 2 + _origin.x,
    //       visibleSize.height / 2 + _origin.y) + " "Vec2({},{}));\n", name, pos.x, pos.y));*/
    //}
    // else
    outCPP.append(fmt::format("{}->setPosition(Vec2({}, {}));\n", name, node->getPosition().x, node->getPosition().y));

    if (node->isVisible() != shadow->isVisible())
    {
        outCPP.append(fmt::format("{}->setVisible({});\n", name, node->isVisible()));
    }
    if (node->getScaleX() != shadow->getScaleX())
    {
        outCPP.append(fmt::format("{}->setScaleX({}f);\n", name, node->getScaleX()));
    }
    if (node->getScaleY() != shadow->getScaleY())
    {
        outCPP.append(fmt::format("{}->setScaleY({}f);\n", name, node->getScaleY()));
    }

    // Rotation
    if (!axNode->axClass->contains("ax::Label"))
    {
        if (node->getRotationSkewX() == node->getRotationSkewY())
        {
            if (node->getRotation() != shadow->getRotation())
            {
                outCPP.append(fmt::format("{}->setRotation({});\n", name, node->getRotation()));
            }
        }
        else
        {
            if (node->getRotationSkewX() != shadow->getRotationSkewX())
            {
                outCPP.append(fmt::format("{}->setRotationSkewX({}f);\n", name, node->getRotationSkewX()));
            }
            if (node->getRotationSkewY() != shadow->getRotationSkewY())
            {
                outCPP.append(fmt::format("{}->setRotationSkewY({}f);\n", name, node->getRotationSkewY()));
            }
        }
    }
    if (node->getAnchorPoint() != shadow->getAnchorPoint())
    {
        outCPP.append(fmt::format("{}->setAnchorPoint(Vec2({}f, {}f));\n", name, node->getAnchorPoint().x,
                                  node->getAnchorPoint().y));
    }
    if (node->getLocalZOrder() != shadow->getLocalZOrder())
    {
        outCPP.append(fmt::format("{}->setLocalZOrder({});\n", name, node->getLocalZOrder()));
    }
    if (node->getGlobalZOrder() != shadow->getGlobalZOrder())
    {
        outCPP.append(fmt::format("{}->setGlobalZOrder({}f);\n", name, node->getGlobalZOrder()));
    }
    if (node->getContentSize() != shadow->getContentSize())
    {
        outCPP.append(fmt::format("{}->setContentSize(ax::Vec2({},{}));\n", name, node->getContentSize().x,
                                  node->getContentSize().y));
    }

    // node->getActionByTag();
    // node->getAnchorPoint();
    // node->getAnchorPointInPoints();
    // node->getBoundingBox();
    // node->getChildren();
    // node->getChildrenCount();
    // node->getColor();
    // node->getDescription();
    // node->getOpacity();
    // node->getPositionNormalized();
    // node->getScene();

    auto parent = node->getParent();
    if (parent && !parent->getName().contains(scene))
    {
        outCPP.append(fmt::format("{}->addChild({}, {});\n", parent->getName().data(), name, node->getLocalZOrder()));
    }
    else if (parent)
        outCPP.append(fmt::format("this->addChild({}, {});\n", name, node->getLocalZOrder()));
    // else: node is the scene/root itself, nothing to addChild

    outCPP.append("\n");
}

void ax::extension::LiveEditor::globalSettings(AxNode* axNode, int iNr)
{
    std::string name = axNode->node->getName().data();
    std::string newName;
    if (name.length() == 0)
    {
        newName = generateName(axNode->axClass->data());
        newName.append(std::to_string(iNr++));
    }
    else
        newName = generateName(name);

    axNode->name = &newName;
    axNode->node->setName(newName.data());

    // shadow
    if (!axNode->shadow)
    {
        axNode->shadow = new ax::Node;
    }

    axNode->shadow->setColor(axNode->node->getColor());
    axNode->shadow->setPosition(axNode->node->getPosition());

    // axNode->shadow->setPositionX(axNode->node->getPositionX());
    // axNode->shadow->setPositionY(axNode->node->getPositionY());
    // axNode->shadow->setPositionZ(axNode->node->getPositionZ());

    axNode->shadow->setScaleX(axNode->node->getScaleX());
    axNode->shadow->setScaleY(axNode->node->getScaleY());
    axNode->shadow->setScaleZ(axNode->node->getScaleZ());
    //   axNode->shadow->setScale(axNode->node->getScale());  crashed!!! sometimes.
    axNode->shadow->setGlobalZOrder(axNode->node->getGlobalZOrder());
    axNode->shadow->setLocalZOrder(axNode->node->getLocalZOrder());
}

ax::Node* ax::extension::LiveEditor::imGuiSprite(ax::Node* node, std::string buttonText)
{
    if (node)
    {
        static ax::Sprite* nodeCurrent = nullptr;
        ax::Sprite* sprite             = (ax::Sprite*)node;
        if (sprite)
        {
            auto texture            = sprite->getTexture();
            std::string texturePath = texture->getPath();
            std::filesystem::path fpath(texturePath);

            std::string filename  = fpath.filename().string();
            std::string directory = fpath.string();
            int contentPos        = directory.find_first_of("Content") - 8;
            std::string dir       = directory;
            if (contentPos > -1)
            {
                directory = directory.substr(contentPos);
            }
            int pos          = texturePath.find("Content/") + 8;
            std::string path = "./";
            path.append(directory.substr(pos));
            //    std::string path = directory.substr(0, directory.length() - filename.length());

            ImGui::PushID(sprite);
            bool pressed = ImGui::Button(buttonText.c_str());  // remove size argument (ImVec2) to auto-resize
            ImGui::PopID();
            if (pressed)
            {
                selectedFileProperty.clear();
                showAssets  = true;
                nodeCurrent = sprite;
            }
            if (showAssets)
            {
                if (!selectedFileProperty.empty())
                {
                    showAssets = false;
                    selectedFileProperty.clear();
                    texturePath = texture->getPath();
                    nodeCurrent->setTexture(currentLEDir);
                    texturePath = texture->getPath();
                };
            }
            ImGui::SameLine();
            //      dir = texturePath;
            ImGui::TextWrapped("%s", path.c_str());
            ax::extension::ImGuiPresenter::getInstance()->image(sprite, ImVec2(256, 256));
        }
        else
        {
            ax::ui::Button* button = (ax::ui::Button*)node;
            if (button)
            {
                static ax::ui::Button* nodeCurrent = nullptr;
                static bool showAssetsN            = false;

                {
                    ax::ResourceData file;
                    if (buttonText.contains("Normal"))
                    {
                        file = button->getNormalFile();
                    }
                    if (buttonText.contains("Pressed"))
                    {
                        file = button->getPressedFile();
                    }
                    if (buttonText.contains("Disable"))
                    {
                        file = button->getDisabledFile();
                    }

                    bool pressedN = ImGui::Button(buttonText.c_str());  // remove size argument (ImVec2) to auto-resize
                    if (pressedN)
                    {
                        selectedFileProperty.clear();
                        showAssets  = true;
                        showAssetsN = true;
                        nodeCurrent = button;
                    }
                    if (showAssetsN)
                    {
                        if (!selectedFileProperty.empty())
                        {
                            showAssets  = false;
                            showAssetsN = false;
                            selectedFileProperty.clear();

                            if (buttonText.contains("Normal"))
                            {
                                nodeCurrent->loadTextureNormal(currentLEDir);
                            }
                            if (buttonText.contains("Pressed"))
                            {
                                nodeCurrent->loadTexturePressed(currentLEDir);
                            }
                            if (buttonText.contains("Disable"))
                            {
                                nodeCurrent->loadTextureDisabled(currentLEDir);
                            }
                        };
                    }

                    ax::ui::Scale9Sprite* scale9Sprite;
                    if (buttonText.contains("Normal"))
                    {
                        scale9Sprite = button->getRendererNormal();
                    }
                    if (buttonText.contains("Pressed"))
                    {
                        scale9Sprite = button->getRendererClicked();
                    }
                    if (buttonText.contains("Disable"))
                    {
                        scale9Sprite = button->getRendererDisabled();
                    }

                    auto textureN = scale9Sprite->getTexture();
                    ImGui::SameLine();
                    ImGui::TextWrapped("%s", file.file.c_str());

                    ax::extension::ImGuiPresenter::getInstance()->image(scale9Sprite, ImVec2(256, 256));
                }
            }
        }
    }
    return node;
}

// ax::AmbientLight
void ax::extension::LiveEditor::ax_AmbientLightFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            //      axNode->node = ax::AmbientLight::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::AmbientLight");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_AmbientLightPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            ax::AmbientLight* obj = dynamic_cast<ax::AmbientLight*>(axNode->node);
            if (obj)
            {
                outHPP.append(fmt::format("ax::AmbientLight* {};\n", obj->getName().data()));
                outCPP.append(fmt::format("{} = ax::AmbientLight::create();\n", obj->getName().data()));
            }
            globalPrint(axNode, 1);
        }
    }
}

void ax::extension::LiveEditor::ax_AmbientLightSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_AmbientLightProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::AnchoredSprite
void ax::extension::LiveEditor::ax_AnchoredSpriteFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::AnchoredSprite::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::AnchoredSprite");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_AnchoredSpritePrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::AnchoredSprite* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::AnchoredSprite::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_AnchoredSpriteSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_AnchoredSpriteProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::AttachNode
void ax::extension::LiveEditor::ax_AttachNodeFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            //    axNode->node = ax::AttachNode::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::AttachNode");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_AttachNodePrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::AttachNode* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::AttachNode::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_AttachNodeSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_AttachNodeProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::BillBoard
void ax::extension::LiveEditor::ax_BillBoardFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::BillBoard::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::BillBoard");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_BillBoardPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::BillBoard* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::BillBoard::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_BillBoardSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_BillBoardProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::Camera
void ax::extension::LiveEditor::ax_CameraFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::Camera::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::Camera");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_CameraPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            //    ax_Camera_Print(axNode);

            outHPP.append(fmt::format("ax::Camera* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::Camera::create();\n", axNode->node->getName().data()));
            globalPrint(axNode, 0);
        }
    }
}

void ax::extension::LiveEditor::ax_CameraSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_CameraProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ClippingNode
void ax::extension::LiveEditor::ax_ClippingNodeFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ClippingNode::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ClippingNode");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ClippingNodePrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ClippingNode* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ClippingNode::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ClippingNodeSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ClippingNodeProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ClippingRectangleNode
void ax::extension::LiveEditor::ax_ClippingRectangleNodeFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ClippingRectangleNode::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ClippingRectangleNode");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ClippingRectangleNodePrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ClippingRectangleNode* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ClippingRectangleNode::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ClippingRectangleNodeSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ClippingRectangleNodeProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::DirectionLight
void ax::extension::LiveEditor::ax_DirectionLightFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            //     axNode->node = ax::DirectionLight::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::DirectionLight");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_DirectionLightPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::DirectionLight* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::DirectionLight::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_DirectionLightSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_DirectionLightProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::DrawNode
void ax::extension::LiveEditor::ax_DrawNodeFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::DrawNode::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::DrawNode");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_DrawNodePrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::DrawNode* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::DrawNode::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_DrawNodeSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_DrawNodeProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::FastTMXLayer
void ax::extension::LiveEditor::ax_FastTMXLayerFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            //     axNode->node = ax::FastTMXLayer::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::FastTMXLayer");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_FastTMXLayerPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::FastTMXLayer* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::FastTMXLayer::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_FastTMXLayerSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_FastTMXLayerProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::FastTMXTiledMap
void ax::extension::LiveEditor::ax_FastTMXTiledMapFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            //    axNode->node = ax::FastTMXTiledMap::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::FastTMXTiledMap");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_FastTMXTiledMapPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::FastTMXTiledMap* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::FastTMXTiledMap::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_FastTMXTiledMapSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_FastTMXTiledMapProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::Label
void ax::extension::LiveEditor::ax_LabelFunc(AxNode* axNode)
{
    static int nr = 1;
    if (axNode)
    {
        float workaroundOutlineSize = -1;
        ax::Label* labelOrginal     = nullptr;
        std::string str             = std::format("{}_{}", "aLabel", nr);

        if (!_selectedAxNode /* && !_selectedAxNode->node*/)
        {
            axNode->node    = Label::createWithTTF(str, "fonts/Marker Felt.ttf", AX_DEFAULT_FONT_LABEL_SIZE);
            axNode->shadow  = Label::createWithTTF(str, "fonts/Marker Felt.ttf", AX_DEFAULT_FONT_LABEL_SIZE);
            _selectedAxNode = axNode;
            return;
        }
        else
            labelOrginal = dynamic_cast<ax::Label*>(_selectedAxNode->node);

        if (!labelOrginal)
        {
            axNode->node    = Label::createWithTTF(str, "fonts/Marker Felt.ttf", AX_DEFAULT_FONT_LABEL_SIZE);
            axNode->shadow  = Label::createWithTTF(str, "fonts/Marker Felt.ttf", AX_DEFAULT_FONT_LABEL_SIZE);
            _selectedAxNode = axNode;
            return;
        }
        // object->getOutlineSize();

        ax::Label* labelNode = nullptr;

        switch (labelOrginal->getLabelType())
        {
        case ax::Label::LabelType::TTF:
        {
            TTFConfig orginalConfig = labelOrginal->getTTFConfig();
            TTFConfig ttfConfig;
            //   TTFConfig ttfConfig("fonts/arial.ttf", 40, GlyphCollection::DYNAMIC, nullptr, true);
            //     std::string path = "fonts/arial.ttf";
            // std::string_view filePath = {};
            ////     orginalConfig.fontFilePath;
            // TTFConfig ttfConfig(filePath, orginalConfig.fontSize, orginalConfig.glyphs,
            //                     orginalConfig.customGlyphs, /* nullable */
            //                orginalConfig.distanceFieldEnabled, orginalConfig.outlineSize, orginalConfig.italics,
            //                orginalConfig.bold, orginalConfig.underline, orginalConfig.strikethrough);

            ttfConfig.fontFilePath = orginalConfig.fontFilePath;
            ttfConfig.customGlyphs = orginalConfig.customGlyphs;
            ttfConfig.glyphs       = orginalConfig.glyphs;
            ttfConfig.fontSize     = orginalConfig.fontSize;
            ttfConfig.faceSize     = orginalConfig.faceSize;
            ttfConfig.outlineSize  = orginalConfig.outlineSize;
            workaroundOutlineSize  = ttfConfig.outlineSize;
            AXLOGD("ttfConfig.outlineSize  {} {}", ttfConfig.outlineSize, labelOrginal->getOutlineSize());

            // if (labelOrginal->getRotationSkewX() == 12.0f)
            //     ttfConfig.distanceFieldEnabled = true;
            // else
            ttfConfig.distanceFieldEnabled = orginalConfig.distanceFieldEnabled;

            //   ttfConfig.distanceFieldEnabled = true;

            ttfConfig.italics       = orginalConfig.italics;
            ttfConfig.bold          = orginalConfig.bold;
            ttfConfig.underline     = orginalConfig.underline;
            ttfConfig.strikethrough = orginalConfig.strikethrough;

            labelNode      = Label::createWithTTF(ttfConfig, labelOrginal->getString());
            axNode->shadow = Label::createWithTTF(ttfConfig, labelOrginal->getString());

            labelNode->setAdditionalKerning(labelOrginal->getAdditionalKerning());
            //       labelNode->setAlignment(labelOrginal->getAlignment());
            labelNode->setHorizontalAlignment(labelOrginal->getHorizontalAlignment());
            labelNode->setVerticalAlignment(labelOrginal->getVerticalAlignment());
            labelNode->setLineSpacing(labelOrginal->getLineSpacing());

            break;
        }
        case ax::Label::LabelType::BMFONT:
        {
            labelNode      = Label::createWithBMFont(labelOrginal->getBMFontFilePath(), labelOrginal->getString());
            axNode->shadow = Label::createWithBMFont(labelOrginal->getBMFontFilePath(), labelOrginal->getString());
            break;
        }
        case ax::Label::LabelType::CHARMAP:
        {
            ax::FontAtlas* fontAtlas = labelOrginal->getFontAtlas();
            labelNode                = Label::createWithCharMap("fonts/tuffy_bold_italic-charmap.plist");
            axNode->shadow           = Label::createWithCharMap("fonts/tuffy_bold_italic-charmap.plist");
            labelNode->setString(labelOrginal->getString());
            break;
        }
        case ax::Label::LabelType::STRING_TEXTURE:
        {
            labelNode      = Label::createWithSystemFont(labelOrginal->getString(), labelOrginal->getSystemFontName(),
                                                         labelOrginal->getSystemFontSize());
            axNode->shadow = Label::createWithSystemFont(labelOrginal->getString(), labelOrginal->getSystemFontName(),
                                                         labelOrginal->getSystemFontSize());
            break;
        }
        default:
            break;
        }
        nr++;

        axNode->axClass = new std::string("ax::Label");
        // labelNode       = dynamic_cast<ax::Label*>(axNode->node);
        if (labelNode)
        {
            // Bold/strikethrough/underline carry-over needs a way to query the original
            // label's current state, which plain ax::Label does not expose; skipped here.

            // labelNode->setEffectColor(labelOrginal->getEffectColor());
            labelNode->setTextColor(labelOrginal->getTextColor());

            // Effects
            LabelEffect effect = labelOrginal->getLabelEffectType();
            if ((int)effect & (int)LabelEffect::GLOW)
            {
                labelNode->enableGlow((Color32)labelOrginal->getEffectColor());
            }
            if ((int)effect & (int)LabelEffect::OUTLINE)
            {
                labelNode->enableOutline((Color32)labelOrginal->getEffectColor(), labelOrginal->getOutlineSize());
                if (labelOrginal->getOutlineSize() == -1)
                {
                    labelNode->enableOutline((Color32)labelOrginal->getEffectColor(), workaroundOutlineSize);
                }
            }

            // Shadow carry-over needs a way to query the original label's current state,
            // which plain ax::Label does not expose; skipped here.

            axNode->node = labelNode;
        }

        axNode->node->setColor(labelOrginal->getColor());
        axNode->node->setScaleX(labelOrginal->getScaleX());
        axNode->node->setScaleY(labelOrginal->getScaleY());
        axNode->node->setRotationSkewX(labelOrginal->getRotationSkewX());  // also italic = 12
        axNode->node->setRotationSkewY(labelOrginal->getRotationSkewY());

        axNode->node->setName(str);
        axNode->node->setTag(nr);
        axNode->node->setContentSize(labelOrginal->getContentSize());
        //  axNode->infoIntern = new std::string(labelOrginal->getString().data());
    }
}

void ax::extension::LiveEditor::ax_LabelPrint(AxNode* axNode)
{
    if (axNode)
    {
        ax::Node* parent = axNode->node->getParent();

        if (parent && parent->getName().contains("MenuItem"))
        {
            AXLOGD("Parent is a ax::MenuItem*");
            return;
        }
        if (axNode->node)
        {
            ax::Label* label = dynamic_cast<ax::Label*>(axNode->node);

            struct aFont
            {
                std::string type;
                std::string path;
                float size;
            };

            aFont a;
            if (label)
            {
                std::string nnn = label->getName().data();
                auto name       = nnn.substr(0, 15);
                outHPP.append(fmt::format("ax::Label* {};\n", name.data()));

                auto labelType = label->getLabelType();
                switch (labelType)
                {
                case ax::Label::LabelType::TTF:
                {
                    auto aTTFConfig = label->getTTFConfig();
                    a.type          = "TTF";
                    a.path          = aTTFConfig.fontFilePath;
                    a.size          = aTTFConfig.fontSize;

                    AXLOGD(">>>>>>>>>\n{}\n<<<<<<<<<<<<<<<<<<<<<<<", label->getString().data());
                    std::string newString   = label->getString().data();
                    std::string toReplace   = "\\";
                    std::string replacement = "-";
                    size_t pos              = newString.find(toReplace);
                    if (pos != std::string::npos)
                    {
                        newString.replace(pos, toReplace.length(), replacement);
                    }
                    outCPP.append(fmt::format("{} = ax::Label::createWithTTF(\"{}\", \"{}\", {});\n", name.data(),
                                              newString.data(), a.path, a.size));

                    break;
                }
                case ax::Label::LabelType::STRING_TEXTURE:
                {
                    //  outCPP.append(fmt::format("ax::Label::LabelType::STRING_TEXTURE"));
                    a.type = "STRING_TEXTURE";
                    a.path = label->getSystemFontName();
                    a.size = label->getSystemFontSize();

                    outCPP.append(fmt::format("{} = ax::Label::createWithTTF(\"{}\", \"{}\", {});\n", name.data(),
                                              label->getString().data(), a.path, a.size));

                    break;
                }
                case ax::Label::LabelType::BMFONT:
                {
                    /*          outCPP.append(fmt::format("BMFONT getSystemFontSize/Name {}/{}", name.data(),
                       label->getSystemFontSize(), label->getSystemFontName().data()));*/
                    a.type = "BMFONT";
                    a.path = label->getSystemFontName();
                    a.size = label->getBMFontSize();

                    outCPP.append(fmt::format("{} = ax::Label::createWithTTF(\"{}\", {}, {});\n", name.data(),
                                              label->getString().data(), a.path, a.size));

                    break;
                }
                case ax::Label::LabelType::CHARMAP:
                {
                    //   outCPP.append(fmt::format("ax::Label::LabelType::CHARMAP"));
                    a.type = "CHARMAP";
                    a.path = "CHARMAP_PATH";
                    a.size = 99.99f;

                    outCPP.append(fmt::format("{} = ax::Label::createWithTTF(\"{}\", {}, {});\n",
                                              label->getString().data(), name.data(), a.path, a.size));

                    break;
                }

                default:
                    break;
                }

                // Italic carry-over needs a way to query the original label's current
                // state, which plain ax::Label does not expose; skipped here.

                // globalPrint() already emits the addChild call (to the real parent, Menu items
                // included), so no separate explicit addChild is needed here.
                globalPrint(axNode, 222);

                // outCPP.append(fmt::format("{}->setTextColor({});\n",  axNode->node->getName().data(),
                // label->getColor().)); outCPP.append(fmt::format("{}->setOutlineSize({});\n", axNode->name->c_str(),
                // label->getOutlineSize())); outCPP.append(fmt::format("{}->setOverflow({});\n", axNode->name->c_str(),
                // label->getOverflow())); outCPP.append(fmt::format("{}->setOutlineSize({});\n", axNode->name->c_str(),
                // label->getOutlineSize())); outCPP.append(fmt::format("{}->setTextAlignment({});\n",
                // axNode->name->c_str(), label->getTextAlignment()));
            }
        }
    }
}

void ax::extension::LiveEditor::ax_LabelSettings(AxNode* axNode)
{
    // LabelFNTGlyphDesigner::LabelFNTGlyphDesigner()
    //{
    //     auto winSize = Director::getInstance()->getWinSize();

    //    auto layer = LayerColor::create(Color32(128, 128, 128, 255));
    //    addChild(layer, -10);

    //    auto label1 = Label::createWithBMFont("fonts/futura-48.fnt", "Testing Glyph Designer");
    //    // Demo for reloadFontAtlasFNT function, after it been called, all UI widget
    //    //  use the special font must reset font, because the old one is invalid.
    //    FontAtlasCache::reloadFontAtlasFNT("fonts/futura-48.fnt", ax::Rect::ZERO, false);
    //    label1->setBMFontFilePath("fonts/futura-48.fnt");
    //    addChild(label1);
    //    label1->setPosition(Vec2(winSize.width / 2, winSize.height * 0.4f));

    //    auto label2 = Label::createWithBMFont("fonts/bitmapFontTest2.fnt", "Hello World");
    //    label2->setPosition(Vec2(winSize.width / 2, winSize.height * 0.6f));
    //    addChild(label2);
    //}

    //     outHPP.append(fmt::format("ax::Label* {};\n", object->name->c_str()));
    //    outCPP.append(fmt::format("{} = ax::Label::create();\n", object->name->c_str()));

    struct aFont
    {
        std::string type;
        std::string path;
        float size;
    };

    aFont a;

    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            ax::Label* label = (ax::Label*)axNode->node;
            if (label)
            {
                //        axNode->shadow = CloneNode();//::Label::create();
                auto labelType = label->getLabelType();
                switch (labelType)
                {
                case ax::Label::LabelType::TTF:
                {
                    ax::TTFConfig aTTFConfig = label->getTTFConfig();
                    a.type                   = "TTF";
                    a.path                   = aTTFConfig.fontFilePath;
                    a.size                   = aTTFConfig.fontSize;

                    // AXLOGD(">>>>>>>>>\n{}\n<<<<<<<<<<<<<<<<<<<<<<<", label->getString().data());
                    // std::string newString   = label->getString().data();
                    // std::string toReplace   = "\\";
                    // std::string replacement = "-";
                    // size_t pos              = newString.find(toReplace);
                    // if (pos != std::string::npos)
                    //{
                    //     newString.replace(pos, toReplace.length(), replacement);
                    // }

                    break;
                }
                case ax::Label::LabelType::STRING_TEXTURE:
                {
                    a.type = "STRING_TEXTURE";
                    a.path = label->getSystemFontName();
                    a.size = label->getSystemFontSize();

                    break;
                }
                case ax::Label::LabelType::BMFONT:
                {
                    a.type = "BMFONT";
                    a.path = label->getBMFontFilePath();
                    a.size = label->getBMFontSize();

                    break;
                }
                case ax::Label::LabelType::CHARMAP:
                {
                    a.type = "CHARMAP";
                    a.path = "CHARMAP_PATH";
                    a.size = 99.99f;
                    break;
                }

                default:
                    break;
                }

                std::string name = axNode->node->getName().data();
                if (name.length() == 0)
                {
                    std::string newName = generateName(axNode->axClass->data());
                    newName.append(std::to_string(iNr++));
                    axNode->name = &newName;
                    axNode->node->setName(newName.data());
                }
            }
            //  axNode->infoIntern = new std::string(label->getString().data());
        }
    }
}

void ax::extension::LiveEditor::ax_LabelProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            struct aFont
            {
                TTFConfig ttfConfig;
                std::string type;
                std::string path;
                float size;
            };

            aFont a;
            TTFConfig orginalConfig;

            ax::Label* labelOrginal = dynamic_cast<ax::Label*>(axNode->node);

            if (labelOrginal)
            {
                auto labelType = labelOrginal->getLabelType();
                switch (labelType)
                {
                case ax::Label::LabelType::TTF:
                {
                    orginalConfig = labelOrginal->getTTFConfig();

                    a.type = "TTF";

                    //        a.ttfConfig = orginalConfig;

                    // a.ttfConfig.bold         = orginalConfig.bold;
                    // a.ttfConfig.customGlyphs = orginalConfig.customGlyphs;
                    // a.ttfConfig.outlineSize  = orginalConfig.outlineSize;

                    // a.ttfConfig.distanceFieldEnabled = orginalConfig.distanceFieldEnabled;

                    // a.ttfConfig.faceSize      = orginalConfig.faceSize;
                    // a.ttfConfig.fontFilePath  = orginalConfig.fontFilePath;
                    // a.ttfConfig.fontSize      = orginalConfig.fontSize;
                    // a.ttfConfig.glyphs        = orginalConfig.glyphs;
                    // a.ttfConfig.italics       = orginalConfig.italics;
                    // a.ttfConfig.outlineSize   = orginalConfig.outlineSize;
                    // a.ttfConfig.strikethrough = orginalConfig.strikethrough;
                    // a.ttfConfig.underline     = orginalConfig.underline;

                    break;
                }
                case ax::Label::LabelType::STRING_TEXTURE:
                {
                    AXLOGD("ax::Label::LabelType::STRING_TEXTURE");
                    a.type = "STRING_TEXTURE";
                    a.path = labelOrginal->getSystemFontName();
                    a.size = labelOrginal->getSystemFontSize();
                    break;
                }
                case ax::Label::LabelType::BMFONT:
                {
                    // AXLOGD("BMFONT getSystemFontSize/Name {}/{}", labelOrginal->getSystemFontSize(),
                    //        labelOrginal->getSystemFontName().data());
                    a.type = "BMFONT";
                    a.path = labelOrginal->getSystemFontName();
                    a.size = labelOrginal->getBMFontSize();
                    break;
                }
                case ax::Label::LabelType::CHARMAP:
                {
                    AXLOGD("ax::Label::LabelType::CHARMAP");
                    a.type = "CHARMAP";
                    a.path = "CHARMAP_PATH";
                    a.size = 99.99f;
                    break;
                }

                default:
                    break;
                }

                ImGui::TextWrapped("%s", a.type.c_str());

                ImGui::PushID(labelOrginal);
                bool pressed = ImGui::Button("...");  // remove size argument (ImVec2) to auto-resize
                ImGui::PopID();
                ImGui::SameLine();
                if (pressed)
                {
                    selectedFileProperty.clear();
                    showAssets = true;
                }
                // if (showAssets)
                //{
                //     if (!selectedFileProperty.empty())
                //     {
                //         showAssets = false;
                //         selectedFileProperty.clear();
                //         texturePath = texture->getPath();
                //         nodeCurrent->setTexture(currentLEDir);
                //         texturePath = texture->getPath();
                //     };
                // }
                // ImGui::SameLine();
                // dir = texturePath;
                // ImGui::TextWrapped("%s", dir.c_str());
                // ax::extension::ImGuiPresenter::getInstance()->image(sprite, ImVec2(256, 256));

                // static char str1[256] = "";
                // strcpy(str1, orginalConfig.fontFilePath.c_str());
                // ImGui::TextWrapped("%s", str1);
                // orginalConfig.fontFilePath = str1;

                // float lfSize = orginalConfig.fontSize;
                // ImGui::PushID("LFSize");
                // ImGui::InputFloat("Size", &lfSize);
                // ImGui::PopID();

                // orginalConfig.fontSize = lfSize;
                ////    labelOrginal->setTTFConfig(orginalConfig);
                // labelOrginal->setTTFFaceSize(lfSize);

                // All ax::Label properties below are described once as a generic template
                // (label + getter + setter) and rendered/edited by one shared function, instead
                // of a hand-written ImGui call per property.
                ax::extension::PropertyTemplate labelProperties;

                labelProperties.push_back({"Text",
                                           [labelOrginal] { return std::string(labelOrginal->getString()); },
                                           [labelOrginal](const ax::extension::PropertyField::Value& v) {
                                               labelOrginal->setString(std::get<std::string>(v));
                                           }});

                labelProperties.push_back({"Text Color",
                                           [labelOrginal] { return labelOrginal->getTextColor(); },
                                           [labelOrginal](const ax::extension::PropertyField::Value& v) {
                                               labelOrginal->setTextColor(std::get<ax::Color32>(v));
                                           }});

                labelProperties.push_back({"H-Align",
                                           [labelOrginal] {
                                               return static_cast<int>(labelOrginal->getHorizontalAlignment());
                                           },
                                           [labelOrginal](const ax::extension::PropertyField::Value& v) {
                                               labelOrginal->setHorizontalAlignment(
                                                   static_cast<ax::TextHAlignment>(std::get<int>(v)));
                                           },
                                           {"Left", "Center", "Right"}});

                labelProperties.push_back({"V-Align",
                                           [labelOrginal] {
                                               return static_cast<int>(labelOrginal->getVerticalAlignment());
                                           },
                                           [labelOrginal](const ax::extension::PropertyField::Value& v) {
                                               labelOrginal->setVerticalAlignment(
                                                   static_cast<ax::TextVAlignment>(std::get<int>(v)));
                                           },
                                           {"Top", "Center", "Bottom"}});

                switch (labelType)
                {
                case ax::Label::LabelType::TTF:
                    labelProperties.push_back({"Font Size", [labelOrginal] { return labelOrginal->getTTFConfig().fontSize; },
                                               [labelOrginal](const ax::extension::PropertyField::Value& v) {
                                                   labelOrginal->setTTFFaceSize(static_cast<int>(std::get<float>(v)));
                                               }});
                    labelProperties.push_back(
                        {"Outline Size", [labelOrginal] { return labelOrginal->getOutlineSize(); }, nullptr});
                    break;
                case ax::Label::LabelType::STRING_TEXTURE:
                    labelProperties.push_back({"Font Size", [labelOrginal] { return labelOrginal->getSystemFontSize(); },
                                               [labelOrginal](const ax::extension::PropertyField::Value& v) {
                                                   labelOrginal->setSystemFontSize(std::get<float>(v));
                                               }});
                    break;
                case ax::Label::LabelType::BMFONT:
                    labelProperties.push_back({"Font Size", [labelOrginal] { return labelOrginal->getBMFontSize(); },
                                               [labelOrginal](const ax::extension::PropertyField::Value& v) {
                                                   labelOrginal->setBMFontSize(std::get<float>(v));
                                               }});
                    break;
                default:
                    labelProperties.push_back({"Font Size", [a] { return a.size; }, nullptr});
                    break;
                }

                ax::extension::drawPropertyTemplate(labelProperties);
            }
        }
    }
}

// ax::LabelAtlas
void ax::extension::LiveEditor::ax_LabelAtlasFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            //        axNode->node = ax::LabelAtlas::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::LabelAtlas");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_LabelAtlasPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::LabelAtlas* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::LabelAtlas::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_LabelAtlasSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_LabelAtlasProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::Layer
void ax::extension::LiveEditor::ax_LayerFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::Layer::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::Layer");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_LayerPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::Layer* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::Layer::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_LayerSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_LayerProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {

            ax::LayerColor* layerColor = dynamic_cast<ax::LayerColor*>(axNode->node);
            //     layerColor->setColor()
        }
    }
}

// ax::LayerColor
void ax::extension::LiveEditor::ax_LayerColorFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::LayerColor::create(Color32(255, 0, 0, 255), 200, 200);
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::LayerColor");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_LayerColorPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::LayerColor* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::LayerColor::create();\n", axNode->node->getName().data()));
            globalPrint(axNode, 0);
        }
    }
}

void ax::extension::LiveEditor::ax_LayerColorSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_LayerColorProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            ax::extension::PropertyTemplate properties;
            properties.push_back({"Color", [axNode] { return axNode->node->getColor(); },
                                  [axNode](const ax::extension::PropertyField::Value& v) {
                                      axNode->node->setColor(std::get<ax::Color32>(v));
                                  }});
            ax::extension::drawPropertyTemplate(properties);
        }
    }
}

// ax::LayerGradient
void ax::extension::LiveEditor::ax_LayerGradientFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {

            ax::LayerGradient* layerGradient = ax::LayerGradient::create(Color32::red, Color32::blue, Vec2(0, 200));
            axNode->node                     = layerGradient;
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::LayerGradient");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_LayerGradientPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::LayerGradient* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::LayerGradient::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_LayerGradientSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_LayerGradientProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::LayerMultiplex
void ax::extension::LiveEditor::ax_LayerMultiplexFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::LayerMultiplex::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::LayerMultiplex");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_LayerMultiplexPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::LayerMultiplex* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::LayerMultiplex::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_LayerMultiplexSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_LayerMultiplexProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::LayerRadialGradient
void ax::extension::LiveEditor::ax_LayerRadialGradientFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::LayerRadialGradient::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::LayerRadialGradient");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_LayerRadialGradientPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::LayerRadialGradient* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::LayerRadialGradient::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_LayerRadialGradientSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_LayerRadialGradientProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

void ax::extension::LiveEditor::ax_MenuFunc(AxNode* axNode)
{
    if (axNode)
    {
        axNode->node = ax::Menu::create();
        if (axNode->node)
        {
            axNode->axClass = new std::string("ax::Menu");
        }
    }
}

void ax::extension::LiveEditor::ax_MenuPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            ax::Menu* menu = dynamic_cast<ax::Menu*>(axNode->node);
            if (menu)
            {
                outCPP.append(fmt::format("// {}\n", menu->getName().data()));
                std::string items;
                for (auto&& child : menu->getChildren())
                {
                    // Menu items must already exist before Menu::create() can reference them, so
                    // print each child here (using its real AxNode, so the later full-tree scan
                    // doesn't print it again) rather than waiting for its own turn in the scan.
                    auto found = std::find_if(axNodeList.begin(), axNodeList.end(),
                                              [child](AxNode* n) { return n->node == child; });
                    if (found != axNodeList.end())
                    {
                        AxNode* childAxNode = *found;
                        functionMap[childAxNode->axClass->data()].axObjectPrint(*this, childAxNode);
                        childAxNode->printedToSource = true;
                    }
                    items.append(child->getName());
                    items.append(", ");
                }
                items.append("nullptr");
                outHPP.append(fmt::format("ax::Menu* {};\n", menu->getName().data()));
                outCPP.append(fmt::format("{} = ax::Menu::create({});\n", menu->getName().data(), items));
                globalPrint(axNode, 444);
            }
        }
    }
}

void ax::extension::LiveEditor::ax_MenuSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_MenuProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            ax::Menu* menu = (ax::Menu*)axNode->node;

            ImGui::Text("Add MenuItem*");
            // ImGui::SameLine();
            // bool menuItemFont = ImGui::Button("*Font");
            ImGui::SameLine();
            bool menuItemLabel = ImGui::Button("*Label");
            ImGui::SameLine();
            bool menuItemImage = ImGui::Button("*Image");
            /*        ImGui::SameLine();
                    bool menuItemSprite = ImGui::Button("*Sprite");*/

            /*           if (menuItemFont)
                       {
                           AxNode* ax = new AxNode();
                           ax_MenuItemFontFunc(ax);
                           axNode->node->addChild(ax->node, 0);
                       }*/
            if (menuItemLabel)
            {
                AxNode* ax = new AxNode();
                ax_MenuItemLabelFunc(ax);
                axNode->node->addChild(ax->node, 0);
            }
            if (menuItemImage)
            {
                AxNode* ax = new AxNode();
                ax_MenuItemImageFunc(ax);
                axNode->node->addChild(ax->node, 0);
            }
            /*          if (menuItemSprite)
                      {
                          AxNode* ax = new AxNode();
                          ax_MenuItemSpriteFunc(ax);
                          axNode->node->addChild(ax->node, 0);
                      }*/

            //   ImGui::PopID();

            std::string* typeID = new std::string((typeid(*menu).name() + 6));

            // for (auto&& child : menu->getChildren())
            //{
            //     if (child)
            //     {
            //         try
            //         {
            //             typeID = new std::string((typeid(child).name() + 6));
            //             AXLOGD("{}: {}", __FUNCTION__, typeID->data());
            //             functionMap[typeID->data()].axObjectProperties(*this, axNode);
            //         }
            //         catch (const std::exception& e)
            //         {

            //            AXLOGD("{}: {} =>  {}", __FUNCTION__, typeID->data(), e.what());
            //        }
            //    }
            //}
        }
    }
}

// ax::MenuItemFont
void ax::extension::LiveEditor::ax_MenuItemFontFunc(AxNode* axNode)
{
    if (axNode)
    {
        axNode->node = MenuItemFont::create("MenuItemFont" /*, const ccMenuCallback& callback*/);
        axNode->node->setPosition(ax::Vec2(AXRANDOM_MINUS1_1() * 20, AXRANDOM_MINUS1_1() * 20));
        if (axNode->node)
        {
            axNode->axClass = new std::string("ax::MenuItemFont");
        }
    }
}

void ax::extension::LiveEditor::ax_MenuItemFontPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            // create()'s default value is "", but MenuItemFont::initWithString() asserts/crashes
            // on an empty string, so a real value must always be captured here rather than
            // emitting a no-argument create() call. There is no Properties UI yet to edit a
            // MenuItemFont's text, so every instance's text is still the creation-time default
            // ("MenuItemFont") -- use the node's own (unique) name instead, so items are at
            // least distinguishable in the generated code.
            std::string value = axNode->node->getName().data();

            outHPP.append(fmt::format("ax::MenuItemFont* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::MenuItemFont::create(\"{}\", AX_CALLBACK_1(<scene>::{}Callback, this));\n",
                                      axNode->node->getName().data(), value, axNode->node->getName().data()));
            // Menu::create() already parents its items (no addChild needed here), but it
            // leaves each item at its own default position, so that still needs capturing.
            outCPP.append(fmt::format("{}->setPosition(Vec2({}, {}));\n", axNode->node->getName().data(),
                                      axNode->node->getPosition().x, axNode->node->getPosition().y));
            outCPP.append(fmt::format("{}->setAnchorPoint(Vec2({}f, {}f));\n", axNode->node->getName().data(),
                                      axNode->node->getAnchorPoint().x, axNode->node->getAnchorPoint().y));
            outCPP.append(fmt::format("\n"));

            ax::extension::LiveEditor::callbackStruct callback;  // = new callbackStruct()
            if (axNode->parent)
            {
                callback.klass = axNode->parent->getName();
            }
            else
                callback.klass = "PeyteEismann";

            callback.function = axNode->node->getName();
            callback.function.append("Callback");
            callback.dhis = "this";
            functionCalls.emplace_back(callback);
        }
    }
}

void ax::extension::LiveEditor::ax_MenuItemFontSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_MenuItemFontProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            std::string* typeID;
            for (auto&& child : axNode->getChildren())
            {
                if (child)
                {
                    try
                    {
                        typeID = new std::string((typeid(child).name() + 6));
                        // functionMap[typeID->data()].axObjectProperties(*this, axNode);
                    }
                    catch (const std::exception& e)
                    {

                        AXLOGD("{}: {} =>  {}", __FUNCTION__, typeID->data(), e.what());
                    }
                }
            }
        }
    }
}

// ax::MenuItemImage
void ax::extension::LiveEditor::ax_MenuItemImageFunc(AxNode* axNode)
{
    if (axNode)
    {
        static int nr   = 0;
        std::string str = std::format("{}_{}", "aMenuItemImage", nr++);

        ax::MenuItemImage* menuItemImageOrginal = nullptr;

        if (!_selectedAxNode /* && !_selectedAxNode->node*/)
        {
            axNode->node   = MenuItemImage::create(placeholder1, placeholder2, placeholder3,
                                                   [=](Object* sender) { AXLOGD("Calling: {}_CallBack", str); });
            axNode->shadow = MenuItemImage::create(placeholder1, placeholder2, placeholder3);
            axNode->node->setPosition(ax::Vec2(0, -1 * nr * axNode->node->getContentSize().height + 10));
            //        _selectedAxNode = axNode;
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::MenuItemImage");
            }
            return;
        }
        else
            menuItemImageOrginal = dynamic_cast<ax::MenuItemImage*>(_selectedAxNode->node);

        if (!menuItemImageOrginal)
        {
            axNode->node   = MenuItemImage::create(placeholder1, placeholder2, placeholder3,
                                                   [=](Object* sender) { AXLOGD("Calling: {}_CallBack", str); });
            axNode->shadow = MenuItemImage::create(placeholder1, placeholder2, placeholder3);
            axNode->node->setPosition(ax::Vec2(0, -1 * nr * axNode->node->getContentSize().height + 10));
            //      _selectedAxNode = axNode;
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::MenuItemImage");
            }
            return;
        }
        ax::MenuItemImage* menuItemImage = (ax::MenuItemImage*)_selectedAxNode->node;

        auto nI = menuItemImage->getNormalImage();
        auto sI = menuItemImage->getSelectedImage();
        auto dI = menuItemImage->getDisabledImage();

        std::string nPath;
        std::string sPath;
        std::string dPath;

        ax::Sprite* sprite = (ax::Sprite*)nI;
        if (sprite)
        {
            auto texture = sprite->getTexture();
            nPath        = texture->getPath();
        }
        sprite = (ax::Sprite*)sI;
        if (sprite)
        {
            auto texture = sprite->getTexture();
            sPath        = texture->getPath();
        }
        sprite = (ax::Sprite*)dI;
        if (sprite)
        {
            auto texture = sprite->getTexture();
            dPath        = texture->getPath();
        }

        axNode->node =
            MenuItemImage::create(nPath, sPath, dPath, [=](Object* sender) { AXLOGD("Calling: {}_CallBack", str); });
        axNode->shadow = MenuItemImage::create(nPath, sPath, dPath);

        axNode->node->setName(str);
        axNode->node->setTag(nr);

        axNode->node->setPosition(ax::Vec2(0, -1 * nr * axNode->node->getContentSize().height + 10));

        if (axNode->node)
        {
            axNode->axClass = new std::string("ax::MenuItemImage");
        }
    }
}

void ax::extension::LiveEditor::ax_MenuItemImagePrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            //  ax::MenuItemImage* MenuItemImage = (ax::MenuItemImage*)axNode->node;
            ax::MenuItemImage* menuItemImage = dynamic_cast<ax::MenuItemImage*>(axNode->node);
            if (menuItemImage)
            {
                std::string nPath    = "";
                std::string sPath    = "";
                std::string dPath    = "";
                ax::Node* normalNode = menuItemImage->getNormalImage();
                if (normalNode)
                {
                    //      ax::Sprite* normalSprite = (ax::Sprite*)normalNode;
                    ax::Sprite* normalSprite = dynamic_cast<ax::Sprite*>(normalNode);
                    if (normalSprite)
                    {
                        std::string normalPath = normalSprite->getTexture()->getPath();
                        nPath                  = normalPath.substr(normalPath.find("Content/") + 8);
                    }
                }

                ax::Node* selectedNode = menuItemImage->getSelectedImage();

                if (selectedNode)
                {
                    //       ax::Sprite* selectedSprite = (ax::Sprite*)selectedNode;
                    ax::Sprite* selectedSprite = dynamic_cast<ax::Sprite*>(selectedNode);
                    if (selectedSprite)
                    {
                        std::string selectedPath = selectedSprite->getTexture()->getPath();
                        sPath                    = selectedPath.substr(selectedPath.find("Content/") + 8);
                    }
                }

                ax::Node* disableNode = menuItemImage->getDisabledImage();
                if (disableNode)
                {
                    //  ax::Sprite* disableSprite = (ax::Sprite*)disableNode;
                    ax::Sprite* disableSprite = dynamic_cast<ax::Sprite*>(disableNode);
                    if (disableSprite)
                    {
                        std::string disablePath = disableSprite->getTexture()->getPath();
                        dPath                   = disablePath.substr(disablePath.find("Content/") + 8);
                    }
                }
                // else
                //     outCPP.append(fmt::format(
                //         "{} = ax::MenuItemImage::create(\"{}\" ,\"{}\", AX_CALLBACK_1(<scene>::{}Callback,
                //         this););\n", axNode->node->getName().data(), nPath, sPath, axNode->node->getName().data()));
                ///*        outCPP.append(fmt::format("{} = ax::MenuItemImage::create(\"{}\" ,\"{}\");\n",
                //                                  axNode->node->getName().data(), nPath, sPath));*/
                outHPP.append(fmt::format("ax::MenuItemImage* {};\n", axNode->node->getName().data()));
                outCPP.append(
                    fmt::format("{} = ax::MenuItemImage::create(\"{}\" ,\"{}\", \"{}\", "
                                "AX_CALLBACK_1(<scene>::{}Callback, this));\n",
                                axNode->node->getName().data(), nPath, sPath, dPath, axNode->node->getName().data()));
                // Menu::create() already parents its items (no addChild needed here), but it
                // leaves each item at its own default position, so that still needs capturing.
                outCPP.append(fmt::format("{}->setPosition(Vec2({}, {}));\n", menuItemImage->getName().data(),
                                          menuItemImage->getPosition().x, menuItemImage->getPosition().y));
                outCPP.append(fmt::format("{}->setAnchorPoint(Vec2({}f, {}f));\n", menuItemImage->getName().data(),
                                          menuItemImage->getAnchorPoint().x, menuItemImage->getAnchorPoint().y));
                outCPP.append(fmt::format("\n"));
                ax::Node* parent       = menuItemImage->getParent();
                std::string parentName = "this";
                if (!parent)
                {
                    outCPP.append(fmt::format("{}->addChild({}, {});\n", parentName, menuItemImage->getName().data(),
                                              menuItemImage->getLocalZOrder()));
                }

                ax::extension::LiveEditor::callbackStruct callback;  // = new callbackStruct()
                callback.klass    = axNode->parent->getName();
                callback.function = axNode->node->getName();
                callback.function.append("Callback");
                callback.dhis = "this";

                functionCalls.emplace_back(callback);
            }
        }
    }
}

void ax::extension::LiveEditor::ax_MenuItemImageSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            //   ax::MenuItemImage* menuItemImage = (ax::MenuItemImage*)axNode->node;
            ax::MenuItemImage* menuItemImage = dynamic_cast<ax::MenuItemImage*>(axNode->node);
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_MenuItemImageProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            //   ax::MenuItemImage* menuItemImage = (ax::MenuItemImage*)axNode->node;
            ax::MenuItemImage* menuItemImage = dynamic_cast<ax::MenuItemImage*>(axNode->node);

            imGuiSprite(menuItemImage->getNormalImage(), "Normal...");
            imGuiSprite(menuItemImage->getSelectedImage(), "Selected...");
            imGuiSprite(menuItemImage->getDisabledImage(), "Disabled...");
        }
    }
}

// ax::MenuItemLabel
void ax::extension::LiveEditor::ax_MenuItemLabelFunc(AxNode* axNode)
{
    if (axNode)
    {
        static int nr    = 1;
        float fontHeight = 24;
        std::string str  = std::format("{}_{}", "aMenuItemLabel", nr++);
        ax::Label* label = Label::createWithTTF(str, "fonts/Marker Felt.ttf", fontHeight);
        if (label)
        {
            //     std::string str = std::format("{}_{}", "aMenuItemLabel", nr++);
            axNode->node = ax::MenuItemLabel::create(
                label, [=](Object* sender) { AXLOGD("Calling: {}_{}_CallBack", "aMenuItemLabel", nr++); });
            if (axNode->node)
            {
                axNode->node->setName(str);
                axNode->node->setTag(nr);
                axNode->node->setPosition(ax::Vec2(0, -1 * nr * fontHeight));
                axNode->axClass = new std::string("ax::MenuItemLabel");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_MenuItemLabelPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            ax::MenuItemLabel* menuItemLabel = dynamic_cast<ax::MenuItemLabel*>(axNode->node);
            if (menuItemLabel)
            {

                // MenuItemLabel::create() takes an already-built Label node, not a raw string, so
                // the inner label has to be created first.
                float fontSize           = 24.f;
                ax::Label* innerLabel    = dynamic_cast<ax::Label*>(menuItemLabel->getLabel());
                if (innerLabel && innerLabel->getLabelType() == ax::Label::LabelType::TTF)
                    fontSize = innerLabel->getTTFConfig().fontSize;

                outHPP.append(fmt::format("ax::MenuItemLabel* {};\n", axNode->node->getName().data()));
                outCPP.append(fmt::format(
                    "{} = ax::MenuItemLabel::create(ax::Label::createWithTTF(\"{}\", \"fonts/arial.ttf\", {}), "
                    "AX_CALLBACK_1(<scene>::{}Callback, this));\n",
                    axNode->node->getName().data(), menuItemLabel->getString().data(), fontSize,
                    axNode->node->getName().data()));
                // Menu::create() already parents its items (no addChild needed here), but it
                // leaves each item at its own default position, so that still needs capturing.
                outCPP.append(fmt::format("{}->setPosition(Vec2({}, {}));\n", menuItemLabel->getName().data(),
                                          menuItemLabel->getPosition().x, menuItemLabel->getPosition().y));
                outCPP.append(fmt::format("{}->setAnchorPoint(Vec2({}f, {}f));\n", menuItemLabel->getName().data(),
                                          menuItemLabel->getAnchorPoint().x, menuItemLabel->getAnchorPoint().y));

                // outCPP.append(fmt::format("{}->addChild({}, {});\n", axNode->node->getParent()->getName(),
                //                           axNode->node->getName().data(), axNode->node->getLocalZOrder()));

                outCPP.append(fmt::format("\n"));

                ax::extension::LiveEditor::callbackStruct callback;  // = new callbackStruct()
                callback.klass    = axNode->parent->getName();
                callback.function = axNode->node->getName();
                callback.function.append("Callback");
                callback.dhis = "this";

                functionCalls.emplace_back(callback);
            }
        }
    }
}

void ax::extension::LiveEditor::ax_MenuItemLabelSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_MenuItemLabelProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            struct aFont
            {
                std::string type;
                std::string path;
                float size;
            };

            aFont a;

            ax::MenuItemLabel* menuItemLabel = dynamic_cast<ax::MenuItemLabel*>(axNode->node);
            if (menuItemLabel)
            {
                ax::Label* label = dynamic_cast<ax::Label*>(menuItemLabel->getLabel());
                if (label)
                {
                    auto labelType = label->getLabelType();
                    switch (labelType)
                    {
                    case ax::Label::LabelType::TTF:
                    {
                        //           AXLOGD("ax::Label::LabelType::TTF");

                        auto aTTFConfig = label->getTTFConfig();
                        a.type          = "TTF";
                        a.path          = aTTFConfig.fontFilePath;
                        a.size          = aTTFConfig.fontSize;
                        break;
                    }
                    case ax::Label::LabelType::STRING_TEXTURE:
                    {
                        AXLOGD("ax::Label::LabelType::STRING_TEXTURE");
                        a.type = "STRING_TEXTURE";
                        a.path = label->getSystemFontName();
                        a.size = label->getSystemFontSize();
                        break;
                    }
                    case ax::Label::LabelType::BMFONT:
                    {
                        AXLOGD("BMFONT getSystemFontSize/Name {}/{}", label->getSystemFontSize(),
                               label->getSystemFontName().data());
                        a.type = "BMFONT";
                        a.path = label->getSystemFontName();
                        a.size = label->getBMFontSize();
                        break;
                    }
                    case ax::Label::LabelType::CHARMAP:
                    {
                        AXLOGD("ax::Label::LabelType::CHARMAP");
                        a.type = "CHARMAP";
                        a.path = "CHARMAP_PATH";
                        a.size = 99.99f;
                        break;
                    }

                    default:
                        break;
                    }

                    ImGui::TextWrapped("%s", a.type.c_str());

                    static char str1[256] = "";
                    strcpy(str1, a.path.c_str());
                    ImGui::TextWrapped("%s", str1);

                    // Text and Font Size are described once as a generic template (label + getter +
                    // setter) and rendered/edited by one shared function, same as ax::Label's own
                    // properties above.
                    ax::extension::PropertyTemplate properties;

                    properties.push_back({"Text", [label] { return std::string(label->getString()); },
                                          [label](const ax::extension::PropertyField::Value& v) {
                                              label->setString(std::get<std::string>(v));
                                          }});

                    switch (labelType)
                    {
                    case ax::Label::LabelType::TTF:
                        properties.push_back({"Font Size", [label] { return label->getTTFConfig().fontSize; },
                                              [label](const ax::extension::PropertyField::Value& v) {
                                                  label->setTTFFaceSize(static_cast<int>(std::get<float>(v)));
                                              }});
                        break;
                    case ax::Label::LabelType::STRING_TEXTURE:
                        properties.push_back({"Font Size", [label] { return label->getSystemFontSize(); },
                                              [label](const ax::extension::PropertyField::Value& v) {
                                                  label->setSystemFontSize(std::get<float>(v));
                                              }});
                        break;
                    case ax::Label::LabelType::BMFONT:
                        properties.push_back({"Font Size", [label] { return label->getBMFontSize(); },
                                              [label](const ax::extension::PropertyField::Value& v) {
                                                  label->setBMFontSize(std::get<float>(v));
                                              }});
                        break;
                    default:
                        properties.push_back({"Font Size", [a] { return a.size; }, nullptr});
                        break;
                    }

                    ax::extension::drawPropertyTemplate(properties);
                }
            }
        }

        // std::string* typeID;
        // for (auto&& child : axNode->getChildren())
        //{
        //     if (child)
        //     {
        //         try
        //         {
        //             AXLOGD("{}: {}", __FUNCTION__, typeID->data());
        //             typeID = new std::string((typeid(*child).name() + 6));
        //             //             functionMap[typeID->data()].axObjectProperties(*this, axNode);
        //         }
        //         catch (const std::exception& e)
        //         {

        //            AXLOGD("{}: {} =>  {}", __FUNCTION__, typeID->data(), e.what());
        //        }
        //    }
        //}
    }
}

// ax::MenuItemSprite
void ax::extension::LiveEditor::ax_MenuItemSpriteFunc(AxNode* axNode)
{
    if (axNode)
    {
        static int nr   = 1;
        std::string str = std::format("{}_{}", "axMenuItemSprite", nr++);

        ax::Vec2 size = {140, 40};
        ax::Sprite* a = ax::Sprite::create();
        a->setTextureRect(Rect(0, 0, size.x, size.y));
        a->setColor(Color32::green);
        //   a->setName("normal");

        ax::Sprite* b = ax::Sprite::create();
        b->setTextureRect(Rect(0, 0, size.x, size.y));
        b->setColor(Color32::red);
        //     b->setName("selected");

        ax::Sprite* c = ax::Sprite::create();
        c->setTextureRect(Rect(0, 0, size.x, size.y));
        //   c->setColor(Color32::red);

        //    axNode->node = ax::MenuItemSprite::create((ax::Node*)a, (ax::Node*)b, (ax::Node*)c /*, Callback*/);
        axNode->node = ax::MenuItemSprite::create((ax::Node*)a, (ax::Node*)b, (ax::Node*)c,
                                                  [=](Object* sender) { AXLOGD("Calling: {}_CallBack", str); });
        axNode->node->setPosition(ax::Vec2(AXRANDOM_MINUS1_1() * 20, AXRANDOM_MINUS1_1() * 20));
        if (axNode->node)
        {
            axNode->axClass = new std::string("ax::MenuItemSprite");
        }
    }
}

void ax::extension::LiveEditor::ax_MenuItemSpritePrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            //  ax::MenuItemSprite* menuItemSprite = (ax::MenuItemSprite*)axNode->node;
            ax::MenuItemSprite* menuItemSprite = dynamic_cast<ax::MenuItemSprite*>(axNode->node);
            if (menuItemSprite)
            {
                std::string nPath = "";
                std::string sPath = "";
                std::string dPath = "";

                ax::Node* normalNode = menuItemSprite->getNormalImage();
                if (normalNode)
                {
                    ax::Sprite* normalSprite = (ax::Sprite*)normalNode;
                    std::string normalPath   = normalSprite->getTexture()->getPath();
                    nPath                    = normalPath.substr(normalPath.find("Content/") + 8);
                }

                ax::Node* selectedNode = menuItemSprite->getSelectedImage();
                if (selectedNode)
                {
                    ax::Sprite* selectedSprite = (ax::Sprite*)selectedNode;
                    std::string selectedPath   = selectedSprite->getTexture()->getPath();
                    sPath                      = selectedPath.substr(selectedPath.find("Content/") + 8);
                }

                ax::Node* disableNode = menuItemSprite->getDisabledImage();
                if (disableNode)
                {
                    ax::Sprite* disableSprite = (ax::Sprite*)disableNode;
                    std::string disablePath   = disableSprite->getTexture()->getPath();
                    dPath                     = disablePath.substr(disablePath.find("Content/") + 8);
                }

                outHPP.append(fmt::format("ax::menuItemSprite* {};\n", axNode->node->getName().data()));
                outCPP.append(fmt::format("{} = ax::menuItemSprite::create(\"{}\" ,\"{}\", \"{}\");\n",
                                          axNode->node->getName().data(), nPath, sPath, dPath));

                outHPP.append(fmt::format("ax::MenuItemSprite* {};\n", axNode->node->getName().data()));
                outCPP.append(fmt::format("{} = ax::MenuItemSprite::create();\n", axNode->node->getName().data()));

                //        outCPP.append(
                // fmt::format("{} = ax::MenuItemLabel::create(\"{}\", AX_CALLBACK_1(<scene>::{}Callback, this);\n",
                //            axNode->node->getName().data(), label->getString().data(),
                //            axNode->node->getName().data()));

                ax::extension::LiveEditor::callbackStruct callback;  // = new callbackStruct()
                callback.klass    = axNode->parent->getName();
                callback.function = axNode->node->getName();
                callback.function.append("Callback");
                callback.dhis = "this";

                functionCalls.emplace_back(callback);
            }
        }
    }
}

void ax::extension::LiveEditor::ax_MenuItemSpriteSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_MenuItemSpriteProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            ax::MenuItemSprite* menuItemSprite = (ax::MenuItemSprite*)axNode->node;
            imGuiSprite(menuItemSprite->getNormalImage(), "Normal...");
            imGuiSprite(menuItemSprite->getSelectedImage(), "Selected...");
            imGuiSprite(menuItemSprite->getDisabledImage(), "Disabled...");
        }
    }
}

// ax::MenuItemToggle
void ax::extension::LiveEditor::ax_MenuItemToggleFunc(AxNode* axNode)
{
    if (axNode)
    {
        axNode->node = ax::MenuItemToggle::create();
        axNode->node->setPosition(ax::Vec2(AXRANDOM_MINUS1_1() * 20, AXRANDOM_MINUS1_1() * 20));
        if (axNode->node)
        {
            axNode->axClass = new std::string("ax::MenuItemToggle");
        }
    }
}

void ax::extension::LiveEditor::ax_MenuItemTogglePrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::MenuItemToggle* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::MenuItemToggle::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_MenuItemToggleSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_MenuItemToggleProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            std::string* typeID;
            for (auto&& child : axNode->getChildren())
            {
                try
                {
                    typeID = new std::string((typeid(*child).name() + 6));
                    functionMap[typeID->data()].axObjectProperties(*this, axNode);
                }
                catch (const std::exception& e)
                {

                    AXLOGD("{}: {} =>  {}", __FUNCTION__, typeID->data(), e.what());
                }
            }
        }
    }
}

// ax::MeshRenderer
void ax::extension::LiveEditor::ax_MeshRendererFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::MeshRenderer::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::MeshRenderer");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_MeshRendererPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::MeshRenderer* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::MeshRenderer::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_MeshRendererSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_MeshRendererProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::MotionStreak
void ax::extension::LiveEditor::ax_MotionStreakFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            //       axNode->node = ax::MotionStreak::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::MotionStreak");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_MotionStreakPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::MotionStreak* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::MotionStreak::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_MotionStreakSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_MotionStreakProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::MotionStreak3D
void ax::extension::LiveEditor::ax_MotionStreak3DFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            //       axNode->node = ax::MotionStreak3D::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::MotionStreak3D");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_MotionStreak3DPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::MotionStreak3D* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::MotionStreak3D::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_MotionStreak3DSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_MotionStreak3DProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::Node
void ax::extension::LiveEditor::ax_NodeFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::Node::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::Node");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_NodePrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::Node* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::Node::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_NodeSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_NodeProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::NodeGrid
void ax::extension::LiveEditor::ax_NodeGridFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::NodeGrid::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::NodeGrid");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_NodeGridPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::NodeGrid* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::NodeGrid::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_NodeGridSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_NodeGridProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ParallaxNode
void ax::extension::LiveEditor::ax_ParallaxNodeFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ParallaxNode::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ParallaxNode");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ParallaxNodePrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ParallaxNode* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ParallaxNode::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ParallaxNodeSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ParallaxNodeProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ParticleBatchNode
void ax::extension::LiveEditor::ax_ParticleBatchNodeFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            //      axNode->node = ax::ParticleBatchNode::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ParticleBatchNode");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleBatchNodePrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ParticleBatchNode* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ParticleBatchNode::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleBatchNodeSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleBatchNodeProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ParticleExplosion
void ax::extension::LiveEditor::ax_ParticleExplosionFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ParticleExplosion::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ParticleExplosion");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleExplosionPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ParticleExplosion* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ParticleExplosion::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleExplosionSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleExplosionProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ParticleFire
void ax::extension::LiveEditor::ax_ParticleFireFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ParticleFire::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ParticleFire");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleFirePrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ParticleFire* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ParticleFire::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleFireSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleFireProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ParticleFireworks
void ax::extension::LiveEditor::ax_ParticleFireworksFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ParticleFireworks::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ParticleFireworks");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleFireworksPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ParticleFireworks* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ParticleFireworks::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleFireworksSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleFireworksProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ParticleFlower
void ax::extension::LiveEditor::ax_ParticleFlowerFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ParticleFlower::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ParticleFlower");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleFlowerPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ParticleFlower* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ParticleFlower::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleFlowerSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleFlowerProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ParticleGalaxy
void ax::extension::LiveEditor::ax_ParticleGalaxyFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ParticleGalaxy::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ParticleGalaxy");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleGalaxyPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ParticleGalaxy* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ParticleGalaxy::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleGalaxySettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleGalaxyProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ParticleMeteor
void ax::extension::LiveEditor::ax_ParticleMeteorFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ParticleMeteor::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ParticleMeteor");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleMeteorPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ParticleMeteor* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ParticleMeteor::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleMeteorSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleMeteorProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ParticleRain
void ax::extension::LiveEditor::ax_ParticleRainFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ParticleRain::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ParticleRain");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleRainPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ParticleRain* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ParticleRain::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleRainSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleRainProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ParticleSmoke
void ax::extension::LiveEditor::ax_ParticleSmokeFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ParticleSmoke::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ParticleSmoke");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleSmokePrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ParticleSmoke* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ParticleSmoke::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleSmokeSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleSmokeProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ParticleSnow
void ax::extension::LiveEditor::ax_ParticleSnowFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ParticleSnow::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ParticleSnow");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleSnowPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ParticleSnow* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ParticleSnow::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleSnowSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleSnowProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ParticleSpiral
void ax::extension::LiveEditor::ax_ParticleSpiralFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ParticleSpiral::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ParticleSpiral");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleSpiralPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ParticleSpiral* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ParticleSpiral::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleSpiralSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleSpiralProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ParticleSun
void ax::extension::LiveEditor::ax_ParticleSunFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ParticleSun::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ParticleSun");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleSunPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ParticleSun* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ParticleSun::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleSunSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleSunProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ParticleSystemQuad
void ax::extension::LiveEditor::ax_ParticleSystemQuadFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ParticleSystemQuad::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ParticleSystemQuad");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleSystemQuadPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ParticleSystemQuad* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ParticleSystemQuad::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleSystemQuadSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ParticleSystemQuadProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::PointLight
void ax::extension::LiveEditor::ax_PointLightFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            //      axNode->node = ax::PointLight::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::PointLight");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_PointLightPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::PointLight* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::PointLight::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_PointLightSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_PointLightProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ProgressTimer
void ax::extension::LiveEditor::ax_ProgressTimerFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            //     axNode->node = ax::ProgressTimer::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ProgressTimer");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ProgressTimerPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ProgressTimer* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ProgressTimer::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ProgressTimerSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ProgressTimerProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::RenderTexture
void ax::extension::LiveEditor::ax_RenderTextureFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            //       axNode->node = ax::RenderTexture::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::RenderTexture");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_RenderTexturePrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::RenderTexture* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::RenderTexture::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_RenderTextureSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_RenderTextureProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::Scene
void ax::extension::LiveEditor::ax_SceneFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::Scene::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::Scene");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ScenePrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::Scene* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::Scene::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_SceneSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_SceneProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::Skybox
void ax::extension::LiveEditor::ax_SkyboxFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::Skybox::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::Skybox");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_SkyboxPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::Skybox* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::Skybox::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_SkyboxSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_SkyboxProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::SpotLight
void ax::extension::LiveEditor::ax_SpotLightFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            //      axNode->node = ax::SpotLight::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::SpotLight");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_SpotLightPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::SpotLight* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::SpotLight::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_SpotLightSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_SpotLightProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::Sprite
void ax::extension::LiveEditor::ax_SpriteFunc(AxNode* axNode)
{
    if (axNode)
    {
        static int nr   = 1;
        std::string str = std::format("{}_{}", "aSprite", nr);
        //   auto node       = Sprite::create(objectPath);
        if (beAClone)
        {
            ax::Sprite* clone = dynamic_cast<ax::Sprite*>(_selectedAxNode->node);

            //        ax::Sprite* clone = (ax::Sprite*)_selectedAxNode->node;
            std::string path = clone->getTexture()->getPath();
            if (!path.empty())
            {
                axNode->node = Sprite::create(clone->getTexture()->getPath());
                //  axNode->infoIntern = new std::string(clone->getTexture()->getPath().data());
            }
            else
            {
                ax::Sprite* a = ax::Sprite::create(placeholder);
                //    a->setTextureRect(Rect(0, 0, 30, 30));
                axNode->node = a;
                //  axNode->infoIntern = new std::string(placeholder);
            }

            axNode->node->setContentSize(clone->getContentSize());
            axNode->node->setScaleX(clone->getScaleX());
            axNode->node->setScaleY(clone->getScaleY());
            axNode->node->setRotationSkewX(clone->getRotationSkewX());
            axNode->node->setRotationSkewY(clone->getRotationSkewY());
        }
        else
        {
            ax::Sprite* a = ax::Sprite::create(placeholder);
            //    a->setTextureRect(Rect(0, 0, 30, 30));
            axNode->node = a;
            //  axNode->infoIntern = new std::string(placeholder);
        }

        axNode->axClass = new std::string("ax::Sprite");
        axNode->node->setName(str);
        axNode->node->setTag(nr++);
    }
}

void ax::extension::LiveEditor::ax_SpritePrint(AxNode* axNode)
{
    if (axNode)
    {
        ax::Node* parent = axNode->node->getParent();
        if (parent)
        {
            if (parent->getName().contains("Menu"))
            {
                AXLOGD("Parent is a ax::Menu*");
                return;
            }
        }
        ax::Sprite* sprite = dynamic_cast<ax::Sprite*>(axNode->node);
        //     ax::Sprite* sprite = (ax::Sprite*)axNode->node;
        if (sprite)
        {
            ax::Node* parent = sprite->getParent();
            if (parent)
            {
                if (parent->getName().contains("Menu"))
                {
                    AXLOGD("=======Parent is a ax::Menu*");
                    return;
                }
            }
            std::string path = sprite->getTexture()->getPath().data();
            if (path.empty())
            {
                AXLOGD("empty:  =======sprite->getTexture()->getPath().data();");
                return;
            }
            int pos = path.find("Content/") + 8;
            path    = path.substr(pos);

            outHPP.append(fmt::format("ax::Sprite* {};\n", axNode->node->getName().data()));
            outCPP.append(
                fmt::format("{} = ax::Sprite::create(\"{}\");\n", axNode->node->getName().data(), path.data()));

            // globalPrint() already emits the addChild call to the real parent, so no separate
            // explicit addChild is needed here.
            globalPrint(axNode, 222);
        }
    }
}

void ax::extension::LiveEditor::ax_SpriteSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            ax::Sprite* sprite = dynamic_cast<ax::Sprite*>(axNode->node);
            //  ax::Sprite* sprite = (ax::Sprite*)axNode->node;
            if (sprite)
            {
                std::string name = axNode->node->getName().data();
                fs::path path    = sprite->getTexture()->getPath();
                //  axNode->infoIntern = new std::string(path.filename().string());
                if (name.length() == 0)
                {
                    std::string newName = generateName(axNode->axClass->data());
                    newName.append(std::to_string(iNr++));

                    // newName.append(" \"");
                    // newName.append(path.filename().string());
                    // newName.append("\"");
                    axNode->name = &newName;

                    axNode->node->setName(newName.data());
                }
            }
        }
    }
}

void ax::extension::LiveEditor::ax_SpriteProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            static ax::Sprite* nodeCurrent = nullptr;
            ax::Sprite* sprite             = dynamic_cast<ax::Sprite*>(_selectedAxNode->node);
            //    ax::Sprite* sprite             = (ax::Sprite*)axNode->node;

            if (sprite)
            {
                auto texture            = sprite->getTexture();
                std::string texturePath = texture->getPath();
                std::filesystem::path fpath(texturePath);

                std::string filename  = fpath.filename().string();
                std::string directory = fpath.string();

                int pos = texturePath.find("Content/") + 8;

                std::string path = directory.substr(pos);  //"./";
                                                           //    path.append(directory.substr(pos));
                /*  directory.substr(0, directory.length() - filename.length());*/

                ImGui::PushID(sprite);
                bool pressed = ImGui::Button("...");  // remove size argument (ImVec2) to auto-resize
                ImGui::PopID();
                if (pressed)
                {
                    selectedFileProperty.clear();
                    showAssets  = true;
                    nodeCurrent = sprite;
                }
                if (showAssets)
                {
                    if (!selectedFileProperty.empty())
                    {
                        showAssets = false;
                        selectedFileProperty.clear();
                        texturePath = texture->getPath();
                        nodeCurrent->setTexture(currentLEDir);
                        texturePath = texture->getPath();
                    };
                }
                ImGui::SameLine();
                //   dir = texturePath;
                ImGui::TextWrapped("%s", path.c_str());
                ax::extension::ImGuiPresenter::getInstance()->image(sprite, ImVec2(256, 256));
            }
        }
    }
}

// ax::SpriteBatchNode
void ax::extension::LiveEditor::ax_SpriteBatchNodeFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            //      axNode->node = ax::SpriteBatchNode::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::SpriteBatchNode");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_SpriteBatchNodePrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::SpriteBatchNode* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::SpriteBatchNode::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_SpriteBatchNodeSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_SpriteBatchNodeProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::Terrain
void ax::extension::LiveEditor::ax_TerrainFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            //       axNode->node = ax::Terrain::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::Terrain");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_TerrainPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::Terrain* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::Terrain::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_TerrainSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_TerrainProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::TextFieldTTF
void ax::extension::LiveEditor::ax_TextFieldTTFFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            // ax::TextFieldTTF no longer exists (replaced by ax::ui::InputField); not ported.
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::TextFieldTTF");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_TextFieldTTFPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            // ax::TextFieldTTF no longer exists (replaced by ax::ui::InputField); not ported.
        }
    }
}

void ax::extension::LiveEditor::ax_TextFieldTTFSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_TextFieldTTFProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::TileMapAtlas
void ax::extension::LiveEditor::ax_TileMapAtlasFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            //        axNode->node = ax::TileMapAtlas::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::TileMapAtlas");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_TileMapAtlasPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::TileMapAtlas* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::TileMapAtlas::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_TileMapAtlasSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_TileMapAtlasProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ui::Button
void ax::extension::LiveEditor::ax_ui_ButtonFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            ax::ui::Button* node = ax::ui::Button::create("ccs-res/hd/cocosui/animationbuttonnormal.png",
                                                          "ccs-res/hd/cocosui/animationbuttonpressed.png");
            if (node)
            {
                axNode->axClass = new std::string("ax::ui::Button");

                node->addTouchEventListener([=](ax::Object* sender, ax::ui::Widget::TouchEventType type) {
                    if (type == ax::ui::Widget::TouchEventType::ENDED)
                    {
                        if ((int)node->getContentSize().width == 280)
                        {
                            node->setContentSize(Size(380.0f, 100.0f));
                        }
                        else
                        {
                            node->setContentSize(Size(280.0f, 150.0f));
                        }
                    }
                });
            }
            axNode->node = node;
        }
    }
}

void ax::extension::LiveEditor::ax_ui_ButtonPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            ax::ui::Button* obj = dynamic_cast<ax::ui::Button*>(axNode->node);
            if (obj)
            {
                outHPP.append(fmt::format("ax::ui::Button* {};\n", obj->getName().data()));
                outCPP.append(fmt::format("{} = ax::ui::Button::create();\n", obj->getName().data()));
            }
            globalPrint(axNode, 1);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_ButtonSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_ButtonProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {

            ax::ui::Button* node = (ax::ui::Button*)axNode->node;

            static ax::ui::Button* nodeCurrentN = nullptr;
            static ax::ui::Button* nodeCurrentP = nullptr;
            static ax::ui::Button* nodeCurrentD = nullptr;

            static bool showAssetsN = false;
            static bool showAssetsP = false;
            static bool showAssetsD = false;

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
    }
}

// ax::ui::CheckBox
void ax::extension::LiveEditor::ax_ui_CheckBoxFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ui::CheckBox::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::CheckBox");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_CheckBoxPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::CheckBox* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::CheckBox::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_CheckBoxSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_CheckBoxProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ui::EditBox
void ax::extension::LiveEditor::ax_ui_EditBoxFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::EditBox");
                axNode->node =
                    ui::EditBox::create(Size(200, 40), ui::Scale9Sprite::create("extensions/green_edit.png"));
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_EditBoxPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::EditBox* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::EditBox::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_EditBoxSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_EditBoxProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ui::HBox
void ax::extension::LiveEditor::ax_ui_HBoxFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ui::HBox::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::HBox");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_HBoxPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::HBox* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::HBox::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_HBoxSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_HBoxProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ui::ImageView
void ax::extension::LiveEditor::ax_ui_ImageViewFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ui::ImageView::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::ImageView");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_ImageViewPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::ImageView* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::ImageView::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_ImageViewSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_ImageViewProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {

            // void Node::updateDisplayedColor(const Color32& parentColor)
            //{
            //     _displayedColor.r = _realColor.r * parentColor.r / 255.0;
            //     _displayedColor.g = _realColor.g * parentColor.g / 255.0;
            //     _displayedColor.b = _realColor.b * parentColor.b / 255.0;

            ax::ui::ImageView* imageView = (ax::ui::ImageView*)axNode->node;

            // Important!!
            imageView->setAutoSize(true);  // was: ignoreContentAdaptWithSize(false)

            // Color and Scale9Enabled are described once as a generic template (label + getter +
            // setter) and rendered/edited by one shared function.
            ax::extension::PropertyTemplate properties;
            properties.push_back({"Color", [imageView] { return imageView->getColor(); },
                                  [imageView](const ax::extension::PropertyField::Value& v) {
                                      imageView->setColor(std::get<ax::Color32>(v));
                                  }});
            properties.push_back({"Scale9 Enabled", [imageView] { return imageView->isScale9Enabled(); },
                                  [imageView](const ax::extension::PropertyField::Value& v) {
                                      imageView->setScale9Enabled(std::get<bool>(v));
                                  }});
            ax::extension::drawPropertyTemplate(properties);

            static ax::ui::Scale9Sprite* nodeCurrent = nullptr;
            ax::ui::Scale9Sprite* scale9Sprite       = (ax::ui::Scale9Sprite*)imageView->getRenderNode();
            scale9Sprite->setContentSize(imageView->getContentSize());
            if (scale9Sprite)
            {
                auto texture            = scale9Sprite->getTexture();
                std::string texturePath = texture->getPath();
                std::filesystem::path fpath(texturePath);

                std::string filename  = fpath.filename().string();
                std::string directory = fpath.string();
                int contentPos        = directory.find_first_of("Content") - 8;
                std::string dir       = directory;
                if (contentPos > -1)
                {
                    directory = directory.substr(contentPos);
                }

                std::string path = directory.substr(0, directory.length() - filename.length());

                ImGui::PushID(scale9Sprite);
                bool pressed = ImGui::Button("...");  // remove size argument (ImVec2) to auto-resize
                ImGui::PopID();
                if (pressed)
                {
                    selectedFileProperty.clear();
                    showAssets  = true;
                    nodeCurrent = scale9Sprite;
                }
                if (showAssets)
                {
                    if (!selectedFileProperty.empty())
                    {
                        showAssets = false;
                        selectedFileProperty.clear();
                        texturePath = texture->getPath();
                        nodeCurrent->setTexture(currentLEDir);
                        texturePath = texture->getPath();
                    };
                }
                ImGui::SameLine();
                dir = texturePath;
                ImGui::TextWrapped("%s", dir.c_str());
                ax::extension::ImGuiPresenter::getInstance()->image(scale9Sprite, ImVec2(256, 256));
            }

            // std::string* typeID = new std::string((typeid(*imageView).name() + 6));
            // for (auto&& child : imageView->getChildren())
            //{
            //     try
            //     {
            //         typeID = new std::string((typeid(*child).name() + 6));
            //         AXLOGD("{}: {}", __FUNCTION__, typeID->data());
            //         functionMap[typeID->data()].axObjectProperties(*this, axNode);
            //     }
            //     catch (const std::exception& e)
            //     {
            //         AXLOGD("{}: {} =>  {}", __FUNCTION__, typeID->data(), e.what());
            //     }
            // }
        }
    }
}

// ax::ui::Layout
void ax::extension::LiveEditor::ax_ui_LayoutFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ui::Layout::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::Layout");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_LayoutPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::Layout* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::Layout::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_LayoutSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_LayoutProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ui::ListView
void ax::extension::LiveEditor::ax_ui_ListViewFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ui::ListView::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::ListView");
                auto listview   = ax::ui::ListView::create();

                ax::Vec2 contentSize = {0, 0};
                for (size_t i = 0; i < 5; i++)
                {
                    auto ui         = ax::ui::Text::create();
                    std::string str = fmt::format("ListView");

                    ui->setString(str.c_str());
                    contentSize.x = MAX(ui->getContentSize().x, contentSize.x);
                    contentSize.y = MAX(ui->getContentSize().y, contentSize.y);
                    ui->setTouchEnabled(true);
                    listview->pushBackCustomItem(ui);
                }

                listview->setContentSize(contentSize * (5));
                listview->setCurSelectedIndex(0);
                listview->setTouchEnabled(true);
                // listview->addEventListener(

                //     listview->getItem(2)->setColor(ax::Color32::red);
                axNode->node = listview;
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_ListViewPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::ListView* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::ListView::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_ListViewSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_ListViewProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ui::LoadingBar
void ax::extension::LiveEditor::ax_ui_LoadingBarFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ui::LoadingBar::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::LoadingBar");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_LoadingBarPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::LoadingBar* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::LoadingBar::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_LoadingBarSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_LoadingBarProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ui::MediaPlayer
void ax::extension::LiveEditor::ax_ui_MediaPlayerFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ui::MediaPlayer::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::MediaPlayer");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_MediaPlayerPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::MediaPlayer* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::MediaPlayer::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_MediaPlayerSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_MediaPlayerProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ui::PageView
void ax::extension::LiveEditor::ax_ui_PageViewFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ui::PageView::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::PageView");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_PageViewPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::PageView* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::PageView::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_PageViewSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_PageViewProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ui::RadioButton
void ax::extension::LiveEditor::ax_ui_RadioButtonFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ui::RadioButton::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::RadioButton");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_RadioButtonPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::RadioButton* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::RadioButton::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_RadioButtonSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_RadioButtonProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ui::RadioButtonGroup
void ax::extension::LiveEditor::ax_ui_RadioButtonGroupFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ui::RadioButtonGroup::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::RadioButtonGroup");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_RadioButtonGroupPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::RadioButtonGroup* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::RadioButtonGroup::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_RadioButtonGroupSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_RadioButtonGroupProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ui::RichText
void ax::extension::LiveEditor::ax_ui_RichTextFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ui::RichText::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::RichText");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_RichTextPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::RichText* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::RichText::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_RichTextSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_RichTextProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ui::Scale9Sprite
void ax::extension::LiveEditor::ax_ui_Scale9SpriteFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ui::Scale9Sprite::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::Scale9Sprite");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_Scale9SpritePrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::Scale9Sprite* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::Scale9Sprite::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_Scale9SpriteSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            ax::ui::Scale9Sprite* scale9Sprite = (ax::ui::Scale9Sprite*)axNode->node;
            if (scale9Sprite)
            {
                std::string name = scale9Sprite->getName().data();
                if (name.length() == 0)
                {
                    std::string newName = generateName(axNode->axClass->data());
                    newName.append(std::to_string(iNr++));
                    // fs::path path = sprite->getTexture()->getPath();
                    // newName.append(" \"");
                    // newName.append(path.filename().string());
                    // newName.append("\"");
                    axNode->name = &newName;

                    axNode->node->setName(newName.data());
                }
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_Scale9SpriteProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            static ax::ui::Scale9Sprite* nodeCurrent = nullptr;
            ax::ui::Scale9Sprite* scale9Sprite       = (ax::ui::Scale9Sprite*)axNode->node;

            if (scale9Sprite)
            {
                auto texture            = scale9Sprite->getTexture();
                std::string texturePath = texture->getPath();
                std::filesystem::path fpath(texturePath);

                std::string filename  = fpath.filename().string();
                std::string directory = fpath.string();
                int contentPos        = directory.find_first_of("Content") - 8;
                std::string dir       = directory;
                if (contentPos > -1)
                {
                    directory = directory.substr(contentPos);
                }

                std::string path = directory.substr(0, directory.length() - filename.length());

                ImGui::PushID(scale9Sprite);
                bool pressed = ImGui::Button("...");  // remove size argument (ImVec2) to auto-resize
                ImGui::PopID();
                if (pressed)
                {
                    selectedFileProperty.clear();
                    showAssets  = true;
                    nodeCurrent = scale9Sprite;
                }
                if (showAssets)
                {
                    if (!selectedFileProperty.empty())
                    {
                        showAssets = false;
                        selectedFileProperty.clear();
                        texturePath = texture->getPath();
                        nodeCurrent->setTexture(currentLEDir);
                        texturePath = texture->getPath();
                    };
                }
                ImGui::SameLine();
                dir = texturePath;
                ImGui::TextWrapped("%s", dir.c_str());
                ax::extension::ImGuiPresenter::getInstance()->image(scale9Sprite, ImVec2(256, 256));
            }
        }
    }
}

// ax::ui::ScrollView
void ax::extension::LiveEditor::ax_ui_ScrollViewFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ui::ScrollView::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::ScrollView");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_ScrollViewPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::ScrollView* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::ScrollView::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_ScrollViewSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_ScrollViewProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ui::Slider
void ax::extension::LiveEditor::ax_ui_SliderFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ui::Slider::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::Slider");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_SliderPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::Slider* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::Slider::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_SliderSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_SliderProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ui::TabControl
void ax::extension::LiveEditor::ax_ui_TabControlFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ui::TabControl::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::TabControl");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_TabControlPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::TabControl* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::TabControl::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_TabControlSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_TabControlProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ui::Text
void ax::extension::LiveEditor::ax_ui_TextFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ui::Text::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::Text");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_TextPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::Text* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::Text::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_TextSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_TextProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ui::TextAtlas
void ax::extension::LiveEditor::ax_ui_TextAtlasFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ui::TextAtlas::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::TextAtlas");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_TextAtlasPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::TextAtlas* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::TextAtlas::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_TextAtlasSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_TextAtlasProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ui::TextBMFont
void ax::extension::LiveEditor::ax_ui_TextBMFontFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ui::TextBMFont::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::TextBMFont");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_TextBMFontPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::TextBMFont* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::TextBMFont::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_TextBMFontSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_TextBMFontProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ui::TextField
void ax::extension::LiveEditor::ax_ui_TextFieldFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            // ax::ui::TextField no longer exists (replaced by ax::ui::InputField); not ported.
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::TextField");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_TextFieldPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            // ax::ui::TextField no longer exists (replaced by ax::ui::InputField); not ported.
        }
    }
}

void ax::extension::LiveEditor::ax_ui_TextFieldSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_TextFieldProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ui::VBox
void ax::extension::LiveEditor::ax_ui_VBoxFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ui::VBox::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::VBox");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_VBoxPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::VBox* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::VBox::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_VBoxSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_VBoxProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ui::WebView
void ax::extension::LiveEditor::ax_ui_WebViewFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ui::WebView::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::WebView");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_WebViewPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::WebView* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::WebView::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_WebViewSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_WebViewProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// ax::ui::Widget
void ax::extension::LiveEditor::ax_ui_WidgetFunc(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            axNode->node = ax::ui::Widget::create();
            if (axNode->node)
            {
                axNode->axClass = new std::string("ax::ui::Widget");
            }
        }
    }
}

void ax::extension::LiveEditor::ax_ui_WidgetPrint(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
            outHPP.append(fmt::format("ax::ui::Widget* {};\n", axNode->node->getName().data()));
            outCPP.append(fmt::format("{} = ax::ui::Widget::create();\n", axNode->node->getName().data()));
        }
    }
}

void ax::extension::LiveEditor::ax_ui_WidgetSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::ax_ui_WidgetProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// spine::SkeletonAnimation (spine not ported; stubbed so functionMap can still register it)
void ax::extension::LiveEditor::spine_SkeletonAnimationFunc(AxNode* axNode) {}

void ax::extension::LiveEditor::spine_SkeletonAnimationPrint(AxNode* axNode) {}

void ax::extension::LiveEditor::spine_SkeletonAnimationSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::spine_SkeletonAnimationProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}

// spine::SkeletonRenderer (spine not ported; stubbed so functionMap can still register it)
void ax::extension::LiveEditor::spine_SkeletonRendererFunc(AxNode* axNode) {}

void ax::extension::LiveEditor::spine_SkeletonRendererPrint(AxNode* axNode) {}

void ax::extension::LiveEditor::spine_SkeletonRendererSettings(AxNode* axNode)
{
    static int iNr = 0;
    static bool resetDone = false;
    if (resetCounters)
    {
        if (!resetDone)
        {
            iNr       = 0;
            resetDone = true;
        }
    }
    else
        resetDone = false;
    if (axNode)
    {
        if (axNode->node)
        {
            globalSettings(axNode, iNr++);
        }
    }
}

void ax::extension::LiveEditor::spine_SkeletonRendererProperties(AxNode* axNode)
{
    if (axNode)
    {
        if (axNode->node)
        {
        }
    }
}
