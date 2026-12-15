#pragma once

#include "LiveEditor/imguis/Grid.h"
#include "LiveEditor/AxNode.h"
//#include "LiveEditor/BezierPath.h"
//#include "LiveEditor/SpritePath.h"

#include "extensions/ExtensionMacros.h"
//
//#include "spine/spine.h"
//#include "spine/spine-axmol.h"


#include "axmol/base/Config.h"
#include "axmol/base/CustomEventListener.h"
#include "axmol/base/RefPtr.h"
#include "axmol/scene/Node.h"

#include "axmol/ui/CocosGUI.h"

#include <filesystem>
#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>

namespace fs = std::filesystem;

namespace ax
{
class Node;
class Scene;

}  // namespace ax

NS_AX_EXT_BEGIN

class LiveEditor : public ax::Scene
{
public:
    // enums
    enum addMethod
    {
        New,
        Clone,
    };

    struct callbackStruct
    {
        std::string klass;
        std::string function;
        std::string dhis;
    };

    bool init() override;

    void update(float delta) override;

    // Properties
    void probertyLabel(ax::Label* node);
    void probertySprite(ax::Sprite* node);
    void probertyButton(ax::ui::Button* node);

    // XML ImGUI
    void DrawTreeNode(ax::Node* node);

    void drawDeapPropertyTree(ax::Node* node);
    void ShowPropertyWindow();
    void ShowTreeWindow();
    void ShowSettingsWindow();
    void ShowAssetsWindow();
    void ShowObjectsWindow();
    void ShowSourceWindow();

    void gotoRenameNode(AxNode* axNode);
    void gotoDeleteNode(AxNode* axNode);
    void convertToNodeSpaceLE(ax::Vec2 pos);
    ax::Node* imGuiSprite(ax::Node* node, std::string buttonText);

    std::string generateName(std::string name);

    ax::Node* createClone();

    // XML nativ
    void createXMLTree(ax::Node* node, int index = 0);
    void createObjectTree(const Node* n, int index);
    void DrawNodeTree(Node* node, int index);
    void scanNodeTree(Node* node, int index = 0);
    void loadNodeTree(Node* node, int index);
    void saveNodeTree(Node* node, int index);
    //   AxNode* createAxmolObjectsFromFile(std::string typeID);
   void createSourceFromAxmolObject();

    bool findAxObject(ax::Node* node, std::string typeID);
    void serializeNodeTree();
    bool saveFile();
    bool loadFile();
    bool saveNodeTree();
    bool loadNodeTree();
    bool loadJsonNodeTree();
    bool saveJsonNodeTree();
    bool saveCPPNodeTree();
    // void showXMLTree(ax::Node* node, int index = 0);

    void on_file_select(const std::filesystem::path& path);
    void on_folder_change(const std::filesystem::path& path);
    // .JSON
    void showJSONTree();

    static LiveEditor* getInstance();
    static void destroyInstance();

    void startPoint(Scene*);  // here is the entry
    void openForCurrentScene();
    void close();

    // bool addPropertyHandler(std::string_view handlerId, std::unique_ptr<InspectPropertyHandler> handler);
    // void removePropertyHandler(const std::string& handlerId);

    void setAutoAddToScenes(bool autoAdd);

    std::string_view getFontPath() const { return _fontPath; }
    float getFontSize() const { return _fontSize; }
    void setFontPath(std::string_view fontPath);
    void setFontSize(float fontSize);
    void drawDirection();

    //   void findFairyGUIObjects(fairygui::GObject*, int index = 0); // class FUIContainer : public ax::Node

    //   void findAxmolObjects(ax::Node*, int index = 0);
    void createSource();
    void createLiveEditorSource();

    //  static ExampleAssetsBrowser assets_browser;

    //  AxNode* cloneAxmolObjects(ax::Node*, int index = 0);

    //int detectAxmolObjects(ax::Node* node);
    //int detectSpineObjects(ax::Node* node);
    //int detectFairyGUIObjects(ax::Node* node);

    void drawCrossAir();
    void drawGrid();
    void debugViewer();
    bool moveObjects(ax::Vec2 pos);

    void DeleteNode();
    void CloneNode();
    bool beAClone = false;

    // int detectAxmolObjects(ax::Node* node);
    // int detectSpinelObjects(ax::Node* node);
    // int detectFairyGUIObjects(ax::Node* node);

    AxNode* addAxmolObjects(addMethod met = addMethod::New);

    std::string objectPath = "Please insert the image path";
    std::string spineJson  = "spine/spineboy-pro.json";
    std::string spineAtlas = "spine/spineboy.atlas";

    //--- ax_AmbientLight
    void ax_AmbientLight_Print(AxNode* axNode);
    void ax_AmbientLight_Func(AxNode* axNode);
    void ax_AmbientLight_Settings(AxNode* axNode);
    void ax_AmbientLight_Properties(AxNode* axNode);
    //---
    //--- ax_AnchoredSprite
    void ax_AnchoredSprite_Print(AxNode* axNode);
    void ax_AnchoredSprite_Func(AxNode* axNode);
    void ax_AnchoredSprite_Settings(AxNode* axNode);
    void ax_AnchoredSprite_Properties(AxNode* axNode);
    //---
    //--- ax_AttachNode
    void ax_AttachNode_Print(AxNode* axNode);
    void ax_AttachNode_Func(AxNode* axNode);
    void ax_AttachNode_Settings(AxNode* axNode);
    void ax_AttachNode_Properties(AxNode* axNode);
    //---
    //--- ax_BillBoard
    void ax_BillBoard_Print(AxNode* axNode);
    void ax_BillBoard_Func(AxNode* axNode);
    void ax_BillBoard_Settings(AxNode* axNode);
    void ax_BillBoard_Properties(AxNode* axNode);
    //---
    //--- ax_Camera
    void ax_Camera_Print(AxNode* axNode);
    void ax_Camera_Func(AxNode* axNode);
    void ax_Camera_Settings(AxNode* axNode);
    void ax_Camera_Properties(AxNode* axNode);
    //---
    //--- ax_ClippingNode
    void ax_ClippingNode_Print(AxNode* axNode);
    void ax_ClippingNode_Func(AxNode* axNode);
    void ax_ClippingNode_Settings(AxNode* axNode);
    void ax_ClippingNode_Properties(AxNode* axNode);
    //---
    //--- ax_ClippingRectangleNode
    void ax_ClippingRectangleNode_Print(AxNode* axNode);
    void ax_ClippingRectangleNode_Func(AxNode* axNode);
    void ax_ClippingRectangleNode_Settings(AxNode* axNode);
    void ax_ClippingRectangleNode_Properties(AxNode* axNode);
    //---
    //--- ax_DirectionLight
    void ax_DirectionLight_Print(AxNode* axNode);
    void ax_DirectionLight_Func(AxNode* axNode);
    void ax_DirectionLight_Settings(AxNode* axNode);
    void ax_DirectionLight_Properties(AxNode* axNode);
    //---
    //--- ax_DrawNode
    void ax_DrawNode_Print(AxNode* axNode);
    void ax_DrawNode_Func(AxNode* axNode);
    void ax_DrawNode_Settings(AxNode* axNode);
    void ax_DrawNode_Properties(AxNode* axNode);
    //---
    //--- ax_FastTMXLayer
    void ax_FastTMXLayer_Print(AxNode* axNode);
    void ax_FastTMXLayer_Func(AxNode* axNode);
    void ax_FastTMXLayer_Settings(AxNode* axNode);
    void ax_FastTMXLayer_Properties(AxNode* axNode);
    //---
    //--- ax_FastTMXTiledMap
    void ax_FastTMXTiledMap_Print(AxNode* axNode);
    void ax_FastTMXTiledMap_Func(AxNode* axNode);
    void ax_FastTMXTiledMap_Settings(AxNode* axNode);
    void ax_FastTMXTiledMap_Properties(AxNode* axNode);
    //---
    //--- ax_Label
    void ax_Label_Print(AxNode* axNode);
    void ax_Label_Func(AxNode* axNode);
    void ax_Label_Settings(AxNode* axNode);
    void ax_Label_Properties(AxNode* axNode);
    //---
    //--- ax_LabelAtlas
    void ax_LabelAtlas_Print(AxNode* axNode);
    void ax_LabelAtlas_Func(AxNode* axNode);
    void ax_LabelAtlas_Settings(AxNode* axNode);
    void ax_LabelAtlas_Properties(AxNode* axNode);
    //---
    //--- ax_Layer
    void ax_Layer_Print(AxNode* axNode);
    void ax_Layer_Func(AxNode* axNode);
    void ax_Layer_Settings(AxNode* axNode);
    void ax_Layer_Properties(AxNode* axNode);
    //---
    //--- ax_LayerColor
    void ax_LayerColor_Print(AxNode* axNode);
    void ax_LayerColor_Func(AxNode* axNode);
    void ax_LayerColor_Settings(AxNode* axNode);
    void ax_LayerColor_Properties(AxNode* axNode);
    //---
    //--- ax_LayerGradient
    void ax_LayerGradient_Print(AxNode* axNode);
    void ax_LayerGradient_Func(AxNode* axNode);
    void ax_LayerGradient_Settings(AxNode* axNode);
    void ax_LayerGradient_Properties(AxNode* axNode);
    //---
    //--- ax_LayerMultiplex
    void ax_LayerMultiplex_Print(AxNode* axNode);
    void ax_LayerMultiplex_Func(AxNode* axNode);
    void ax_LayerMultiplex_Settings(AxNode* axNode);
    void ax_LayerMultiplex_Properties(AxNode* axNode);
    //---
    //--- ax_LayerRadialGradient
    void ax_LayerRadialGradient_Print(AxNode* axNode);
    void ax_LayerRadialGradient_Func(AxNode* axNode);
    void ax_LayerRadialGradient_Settings(AxNode* axNode);
    void ax_LayerRadialGradient_Properties(AxNode* axNode);
    //---
    //--- ax_Menu
    void ax_Menu_Print(AxNode* axNode);
    void ax_Menu_Func(AxNode* axNode);
    void ax_Menu_Settings(AxNode* axNode);
    void ax_Menu_Properties(AxNode* axNode);
    //---
    //--- ax_MenuItemFont
    void ax_MenuItemFont_Print(AxNode* axNode);
    void ax_MenuItemFont_Func(AxNode* axNode);
    void ax_MenuItemFont_Settings(AxNode* axNode);
    void ax_MenuItemFont_Properties(AxNode* axNode);
    //---
    //--- ax_MenuItemImage
    void ax_MenuItemImage_Print(AxNode* axNode);
    void ax_MenuItemImage_Func(AxNode* axNode);
    void ax_MenuItemImage_Settings(AxNode* axNode);
    void ax_MenuItemImage_Properties(AxNode* axNode);
    //---
    //--- ax_MenuItemLabel
    void ax_MenuItemLabel_Print(AxNode* axNode);
    void ax_MenuItemLabel_Func(AxNode* axNode);
    void ax_MenuItemLabel_Settings(AxNode* axNode);
    void ax_MenuItemLabel_Properties(AxNode* axNode);
    //---
    //--- ax_MenuItemSprite
    void ax_MenuItemSprite_Print(AxNode* axNode);
    void ax_MenuItemSprite_Func(AxNode* axNode);
    void ax_MenuItemSprite_Settings(AxNode* axNode);
    void ax_MenuItemSprite_Properties(AxNode* axNode);
    //---
    //--- ax_MenuItemToggle
    void ax_MenuItemToggle_Print(AxNode* axNode);
    void ax_MenuItemToggle_Func(AxNode* axNode);
    void ax_MenuItemToggle_Settings(AxNode* axNode);
    void ax_MenuItemToggle_Properties(AxNode* axNode);
    //---
    //--- ax_MeshRenderer
    void ax_MeshRenderer_Print(AxNode* axNode);
    void ax_MeshRenderer_Func(AxNode* axNode);
    void ax_MeshRenderer_Settings(AxNode* axNode);
    void ax_MeshRenderer_Properties(AxNode* axNode);
    //---
    //--- ax_MotionStreak
    void ax_MotionStreak_Print(AxNode* axNode);
    void ax_MotionStreak_Func(AxNode* axNode);
    void ax_MotionStreak_Settings(AxNode* axNode);
    void ax_MotionStreak_Properties(AxNode* axNode);
    //---
    //--- ax_MotionStreak3D
    void ax_MotionStreak3D_Print(AxNode* axNode);
    void ax_MotionStreak3D_Func(AxNode* axNode);
    void ax_MotionStreak3D_Settings(AxNode* axNode);
    void ax_MotionStreak3D_Properties(AxNode* axNode);
    //---
    //--- ax_Node
    void ax_Node_Print(AxNode* axNode);
    void ax_Node_Func(AxNode* axNode);
    void ax_Node_Settings(AxNode* axNode);
    void ax_Node_Properties(AxNode* axNode);
    //---
    //--- ax_NodeGrid
    void ax_NodeGrid_Print(AxNode* axNode);
    void ax_NodeGrid_Func(AxNode* axNode);
    void ax_NodeGrid_Settings(AxNode* axNode);
    void ax_NodeGrid_Properties(AxNode* axNode);
    //---
    //--- ax_ParallaxNode
    void ax_ParallaxNode_Print(AxNode* axNode);
    void ax_ParallaxNode_Func(AxNode* axNode);
    void ax_ParallaxNode_Settings(AxNode* axNode);
    void ax_ParallaxNode_Properties(AxNode* axNode);
    //---
    //--- ax_ParticleBatchNode
    void ax_ParticleBatchNode_Print(AxNode* axNode);
    void ax_ParticleBatchNode_Func(AxNode* axNode);
    void ax_ParticleBatchNode_Settings(AxNode* axNode);
    void ax_ParticleBatchNode_Properties(AxNode* axNode);
    //---
    //--- ax_ParticleExplosion
    void ax_ParticleExplosion_Print(AxNode* axNode);
    void ax_ParticleExplosion_Func(AxNode* axNode);
    void ax_ParticleExplosion_Settings(AxNode* axNode);
    void ax_ParticleExplosion_Properties(AxNode* axNode);
    //---
    //--- ax_ParticleFire
    void ax_ParticleFire_Print(AxNode* axNode);
    void ax_ParticleFire_Func(AxNode* axNode);
    void ax_ParticleFire_Settings(AxNode* axNode);
    void ax_ParticleFire_Properties(AxNode* axNode);
    //---
    //--- ax_ParticleFireworks
    void ax_ParticleFireworks_Print(AxNode* axNode);
    void ax_ParticleFireworks_Func(AxNode* axNode);
    void ax_ParticleFireworks_Settings(AxNode* axNode);
    void ax_ParticleFireworks_Properties(AxNode* axNode);
    //---
    //--- ax_ParticleFlower
    void ax_ParticleFlower_Print(AxNode* axNode);
    void ax_ParticleFlower_Func(AxNode* axNode);
    void ax_ParticleFlower_Settings(AxNode* axNode);
    void ax_ParticleFlower_Properties(AxNode* axNode);
    //---
    //--- ax_ParticleGalaxy
    void ax_ParticleGalaxy_Print(AxNode* axNode);
    void ax_ParticleGalaxy_Func(AxNode* axNode);
    void ax_ParticleGalaxy_Settings(AxNode* axNode);
    void ax_ParticleGalaxy_Properties(AxNode* axNode);
    //---
    //--- ax_ParticleMeteor
    void ax_ParticleMeteor_Print(AxNode* axNode);
    void ax_ParticleMeteor_Func(AxNode* axNode);
    void ax_ParticleMeteor_Settings(AxNode* axNode);
    void ax_ParticleMeteor_Properties(AxNode* axNode);
    //---
    //--- ax_ParticleRain
    void ax_ParticleRain_Print(AxNode* axNode);
    void ax_ParticleRain_Func(AxNode* axNode);
    void ax_ParticleRain_Settings(AxNode* axNode);
    void ax_ParticleRain_Properties(AxNode* axNode);
    //---
    //--- ax_ParticleSmoke
    void ax_ParticleSmoke_Print(AxNode* axNode);
    void ax_ParticleSmoke_Func(AxNode* axNode);
    void ax_ParticleSmoke_Settings(AxNode* axNode);
    void ax_ParticleSmoke_Properties(AxNode* axNode);
    //---
    //--- ax_ParticleSnow
    void ax_ParticleSnow_Print(AxNode* axNode);
    void ax_ParticleSnow_Func(AxNode* axNode);
    void ax_ParticleSnow_Settings(AxNode* axNode);
    void ax_ParticleSnow_Properties(AxNode* axNode);
    //---
    //--- ax_ParticleSpiral
    void ax_ParticleSpiral_Print(AxNode* axNode);
    void ax_ParticleSpiral_Func(AxNode* axNode);
    void ax_ParticleSpiral_Settings(AxNode* axNode);
    void ax_ParticleSpiral_Properties(AxNode* axNode);
    //---
    //--- ax_ParticleSun
    void ax_ParticleSun_Print(AxNode* axNode);
    void ax_ParticleSun_Func(AxNode* axNode);
    void ax_ParticleSun_Settings(AxNode* axNode);
    void ax_ParticleSun_Properties(AxNode* axNode);
    //---
    //--- ax_ParticleSystemQuad
    void ax_ParticleSystemQuad_Print(AxNode* axNode);
    void ax_ParticleSystemQuad_Func(AxNode* axNode);
    void ax_ParticleSystemQuad_Settings(AxNode* axNode);
    void ax_ParticleSystemQuad_Properties(AxNode* axNode);
    //---
    //--- ax_PointLight
    void ax_PointLight_Print(AxNode* axNode);
    void ax_PointLight_Func(AxNode* axNode);
    void ax_PointLight_Settings(AxNode* axNode);
    void ax_PointLight_Properties(AxNode* axNode);
    //---
    //--- ax_ProgressTimer
    void ax_ProgressTimer_Print(AxNode* axNode);
    void ax_ProgressTimer_Func(AxNode* axNode);
    void ax_ProgressTimer_Settings(AxNode* axNode);
    void ax_ProgressTimer_Properties(AxNode* axNode);
    //---
    //--- ax_RenderTexture
    void ax_RenderTexture_Print(AxNode* axNode);
    void ax_RenderTexture_Func(AxNode* axNode);
    void ax_RenderTexture_Settings(AxNode* axNode);
    void ax_RenderTexture_Properties(AxNode* axNode);
    //---
    //--- ax_Scene
    void ax_Scene_Print(AxNode* axNode);
    void ax_Scene_Func(AxNode* axNode);
    void ax_Scene_Settings(AxNode* axNode);
    void ax_Scene_Properties(AxNode* axNode);
    //---
    //--- ax_Skybox
    void ax_Skybox_Print(AxNode* axNode);
    void ax_Skybox_Func(AxNode* axNode);
    void ax_Skybox_Settings(AxNode* axNode);
    void ax_Skybox_Properties(AxNode* axNode);
    //---
    //--- ax_SpotLight
    void ax_SpotLight_Print(AxNode* axNode);
    void ax_SpotLight_Func(AxNode* axNode);
    void ax_SpotLight_Settings(AxNode* axNode);
    void ax_SpotLight_Properties(AxNode* axNode);
    //---
    //--- ax_Sprite
    void ax_Sprite_Print(AxNode* axNode);
    void ax_Sprite_Func(AxNode* axNode);
    void ax_Sprite_Settings(AxNode* axNode);
    void ax_Sprite_Properties(AxNode* axNode);
    //---
    //--- ax_SpriteBatchNode
    void ax_SpriteBatchNode_Print(AxNode* axNode);
    void ax_SpriteBatchNode_Func(AxNode* axNode);
    void ax_SpriteBatchNode_Settings(AxNode* axNode);
    void ax_SpriteBatchNode_Properties(AxNode* axNode);
    //---
    //--- ax_Terrain
    void ax_Terrain_Print(AxNode* axNode);
    void ax_Terrain_Func(AxNode* axNode);
    void ax_Terrain_Settings(AxNode* axNode);
    void ax_Terrain_Properties(AxNode* axNode);
    //---
    //--- ax_TextFieldTTF
    void ax_TextFieldTTF_Print(AxNode* axNode);
    void ax_TextFieldTTF_Func(AxNode* axNode);
    void ax_TextFieldTTF_Settings(AxNode* axNode);
    void ax_TextFieldTTF_Properties(AxNode* axNode);
    //---
    //--- ax_TileMapAtlas
    void ax_TileMapAtlas_Print(AxNode* axNode);
    void ax_TileMapAtlas_Func(AxNode* axNode);
    void ax_TileMapAtlas_Settings(AxNode* axNode);
    void ax_TileMapAtlas_Properties(AxNode* axNode);
    //---
    //--- ax_ui_Button
    void ax_ui_Button_Print(AxNode* axNode);
    void ax_ui_Button_Func(AxNode* axNode);
    void ax_ui_Button_Settings(AxNode* axNode);
    void ax_ui_Button_Properties(AxNode* axNode);
    //---
    //--- ax_ui_CheckBox
    void ax_ui_CheckBox_Print(AxNode* axNode);
    void ax_ui_CheckBox_Func(AxNode* axNode);
    void ax_ui_CheckBox_Settings(AxNode* axNode);
    void ax_ui_CheckBox_Properties(AxNode* axNode);
    //---
    //--- ax_ui_EditBox
    void ax_ui_EditBox_Print(AxNode* axNode);
    void ax_ui_EditBox_Func(AxNode* axNode);
    void ax_ui_EditBox_Settings(AxNode* axNode);
    void ax_ui_EditBox_Properties(AxNode* axNode);
    //---
    //--- ax_ui_HBox
    void ax_ui_HBox_Print(AxNode* axNode);
    void ax_ui_HBox_Func(AxNode* axNode);
    void ax_ui_HBox_Settings(AxNode* axNode);
    void ax_ui_HBox_Properties(AxNode* axNode);
    //---
    //--- ax_ui_ImageView
    void ax_ui_ImageView_Print(AxNode* axNode);
    void ax_ui_ImageView_Func(AxNode* axNode);
    void ax_ui_ImageView_Settings(AxNode* axNode);
    void ax_ui_ImageView_Properties(AxNode* axNode);
    //---
    //--- ax_ui_Layout
    void ax_ui_Layout_Print(AxNode* axNode);
    void ax_ui_Layout_Func(AxNode* axNode);
    void ax_ui_Layout_Settings(AxNode* axNode);
    void ax_ui_Layout_Properties(AxNode* axNode);
    //---
    //--- ax_ui_ListView
    void ax_ui_ListView_Print(AxNode* axNode);
    void ax_ui_ListView_Func(AxNode* axNode);
    void ax_ui_ListView_Settings(AxNode* axNode);
    void ax_ui_ListView_Properties(AxNode* axNode);
    //---
    //--- ax_ui_LoadingBar
    void ax_ui_LoadingBar_Print(AxNode* axNode);
    void ax_ui_LoadingBar_Func(AxNode* axNode);
    void ax_ui_LoadingBar_Settings(AxNode* axNode);
    void ax_ui_LoadingBar_Properties(AxNode* axNode);
    //---
    //--- ax_ui_MediaPlayer
    void ax_ui_MediaPlayer_Print(AxNode* axNode);
    void ax_ui_MediaPlayer_Func(AxNode* axNode);
    void ax_ui_MediaPlayer_Settings(AxNode* axNode);
    void ax_ui_MediaPlayer_Properties(AxNode* axNode);
    //---
    //--- ax_ui_PageView
    void ax_ui_PageView_Print(AxNode* axNode);
    void ax_ui_PageView_Func(AxNode* axNode);
    void ax_ui_PageView_Settings(AxNode* axNode);
    void ax_ui_PageView_Properties(AxNode* axNode);
    //---
    //--- ax_ui_RadioButton
    void ax_ui_RadioButton_Print(AxNode* axNode);
    void ax_ui_RadioButton_Func(AxNode* axNode);
    void ax_ui_RadioButton_Settings(AxNode* axNode);
    void ax_ui_RadioButton_Properties(AxNode* axNode);
    //---
    //--- ax_ui_RadioButtonGroup
    void ax_ui_RadioButtonGroup_Print(AxNode* axNode);
    void ax_ui_RadioButtonGroup_Func(AxNode* axNode);
    void ax_ui_RadioButtonGroup_Settings(AxNode* axNode);
    void ax_ui_RadioButtonGroup_Properties(AxNode* axNode);
    //---
    //--- ax_ui_RichText
    void ax_ui_RichText_Print(AxNode* axNode);
    void ax_ui_RichText_Func(AxNode* axNode);
    void ax_ui_RichText_Settings(AxNode* axNode);
    void ax_ui_RichText_Properties(AxNode* axNode);
    //---
    //--- ax_ui_Scale9Sprite
    void ax_ui_Scale9Sprite_Print(AxNode* axNode);
    void ax_ui_Scale9Sprite_Func(AxNode* axNode);
    void ax_ui_Scale9Sprite_Settings(AxNode* axNode);
    void ax_ui_Scale9Sprite_Properties(AxNode* axNode);
    //---
    //--- ax_ui_ScrollView
    void ax_ui_ScrollView_Print(AxNode* axNode);
    void ax_ui_ScrollView_Func(AxNode* axNode);
    void ax_ui_ScrollView_Settings(AxNode* axNode);
    void ax_ui_ScrollView_Properties(AxNode* axNode);
    //---
    //--- ax_ui_Slider
    void ax_ui_Slider_Print(AxNode* axNode);
    void ax_ui_Slider_Func(AxNode* axNode);
    void ax_ui_Slider_Settings(AxNode* axNode);
    void ax_ui_Slider_Properties(AxNode* axNode);
    //---
    //--- ax_ui_TabControl
    void ax_ui_TabControl_Print(AxNode* axNode);
    void ax_ui_TabControl_Func(AxNode* axNode);
    void ax_ui_TabControl_Settings(AxNode* axNode);
    void ax_ui_TabControl_Properties(AxNode* axNode);
    //---
    //--- ax_ui_Text
    void ax_ui_Text_Print(AxNode* axNode);
    void ax_ui_Text_Func(AxNode* axNode);
    void ax_ui_Text_Settings(AxNode* axNode);
    void ax_ui_Text_Properties(AxNode* axNode);
    //---
    //--- ax_ui_TextAtlas
    void ax_ui_TextAtlas_Print(AxNode* axNode);
    void ax_ui_TextAtlas_Func(AxNode* axNode);
    void ax_ui_TextAtlas_Settings(AxNode* axNode);
    void ax_ui_TextAtlas_Properties(AxNode* axNode);
    //---
    //--- ax_ui_TextBMFont
    void ax_ui_TextBMFont_Print(AxNode* axNode);
    void ax_ui_TextBMFont_Func(AxNode* axNode);
    void ax_ui_TextBMFont_Settings(AxNode* axNode);
    void ax_ui_TextBMFont_Properties(AxNode* axNode);
    //---
    //--- ax_ui_TextField
    void ax_ui_TextField_Print(AxNode* axNode);
    void ax_ui_TextField_Func(AxNode* axNode);
    void ax_ui_TextField_Settings(AxNode* axNode);
    void ax_ui_TextField_Properties(AxNode* axNode);
    //---
    //--- ax_ui_VBox
    void ax_ui_VBox_Print(AxNode* axNode);
    void ax_ui_VBox_Func(AxNode* axNode);
    void ax_ui_VBox_Settings(AxNode* axNode);
    void ax_ui_VBox_Properties(AxNode* axNode);
    //---
    //--- ax_ui_WebView
    void ax_ui_WebView_Print(AxNode* axNode);
    void ax_ui_WebView_Func(AxNode* axNode);
    void ax_ui_WebView_Settings(AxNode* axNode);
    void ax_ui_WebView_Properties(AxNode* axNode);
    //---
    //--- ax_ui_Widget
    void ax_ui_Widget_Print(AxNode* axNode);
    void ax_ui_Widget_Func(AxNode* axNode);
    void ax_ui_Widget_Settings(AxNode* axNode);
    void ax_ui_Widget_Properties(AxNode* axNode);
    //---
    //--- spine_SkeletonAnimation
    void spine_SkeletonAnimation_Print(AxNode* axNode);
    void spine_SkeletonAnimation_Func(AxNode* axNode);
    void spine_SkeletonAnimation_Settings(AxNode* axNode);
    void spine_SkeletonAnimation_Properties(AxNode* axNode);
    //---
    //--- spine_SkeletonRenderer
    void spine_SkeletonRenderer_Print(AxNode* axNode);
    void spine_SkeletonRenderer_Func(AxNode* axNode);
    void spine_SkeletonRenderer_Settings(AxNode* axNode);
    void spine_SkeletonRenderer_Properties(AxNode* axNode);

//--- ax_AmbientLight
    void ax_AmbientLightPrint(AxNode* axNode);
    void ax_AmbientLightFunc(AxNode* axNode);
    void ax_AmbientLightSettings(AxNode* axNode);
    void ax_AmbientLightProperties(AxNode* axNode);
    //---
    //--- ax_AnchoredSprite
    void ax_AnchoredSpritePrint(AxNode* axNode);
    void ax_AnchoredSpriteFunc(AxNode* axNode);
    void ax_AnchoredSpriteSettings(AxNode* axNode);
    void ax_AnchoredSpriteProperties(AxNode* axNode);
    //---
    //--- ax_AttachNode
    void ax_AttachNodePrint(AxNode* axNode);
    void ax_AttachNodeFunc(AxNode* axNode);
    void ax_AttachNodeSettings(AxNode* axNode);
    void ax_AttachNodeProperties(AxNode* axNode);
    //---
    //--- ax_BillBoard
    void ax_BillBoardPrint(AxNode* axNode);
    void ax_BillBoardFunc(AxNode* axNode);
    void ax_BillBoardSettings(AxNode* axNode);
    void ax_BillBoardProperties(AxNode* axNode);
    //---
    //--- ax_Camera
    void ax_CameraPrint(AxNode* axNode);
    void ax_CameraFunc(AxNode* axNode);
    void ax_CameraSettings(AxNode* axNode);
    void ax_CameraProperties(AxNode* axNode);
    //---
    //--- ax_ClippingNode
    void ax_ClippingNodePrint(AxNode* axNode);
    void ax_ClippingNodeFunc(AxNode* axNode);
    void ax_ClippingNodeSettings(AxNode* axNode);
    void ax_ClippingNodeProperties(AxNode* axNode);
    //---
    //--- ax_ClippingRectangleNode
    void ax_ClippingRectangleNodePrint(AxNode* axNode);
    void ax_ClippingRectangleNodeFunc(AxNode* axNode);
    void ax_ClippingRectangleNodeSettings(AxNode* axNode);
    void ax_ClippingRectangleNodeProperties(AxNode* axNode);
    //---
    //--- ax_DirectionLight
    void ax_DirectionLightPrint(AxNode* axNode);
    void ax_DirectionLightFunc(AxNode* axNode);
    void ax_DirectionLightSettings(AxNode* axNode);
    void ax_DirectionLightProperties(AxNode* axNode);
    //---
    //--- ax_DrawNode
    void ax_DrawNodePrint(AxNode* axNode);
    void ax_DrawNodeFunc(AxNode* axNode);
    void ax_DrawNodeSettings(AxNode* axNode);
    void ax_DrawNodeProperties(AxNode* axNode);
    //---
    //--- ax_FastTMXLayer
    void ax_FastTMXLayerPrint(AxNode* axNode);
    void ax_FastTMXLayerFunc(AxNode* axNode);
    void ax_FastTMXLayerSettings(AxNode* axNode);
    void ax_FastTMXLayerProperties(AxNode* axNode);
    //---
    //--- ax_FastTMXTiledMap
    void ax_FastTMXTiledMapPrint(AxNode* axNode);
    void ax_FastTMXTiledMapFunc(AxNode* axNode);
    void ax_FastTMXTiledMapSettings(AxNode* axNode);
    void ax_FastTMXTiledMapProperties(AxNode* axNode);
    //---
    //--- ax_Label
    void ax_LabelPrint(AxNode* axNode);
    void ax_LabelFunc(AxNode* axNode);
    void ax_LabelSettings(AxNode* axNode);
    void ax_LabelProperties(AxNode* axNode);
    //---
    //--- ax_LabelAtlas
    void ax_LabelAtlasPrint(AxNode* axNode);
    void ax_LabelAtlasFunc(AxNode* axNode);
    void ax_LabelAtlasSettings(AxNode* axNode);
    void ax_LabelAtlasProperties(AxNode* axNode);
    //---
    //--- ax_Layer
    void ax_LayerPrint(AxNode* axNode);
    void ax_LayerFunc(AxNode* axNode);
    void ax_LayerSettings(AxNode* axNode);
    void ax_LayerProperties(AxNode* axNode);
    //---
    //--- ax_LayerColor
    void ax_LayerColorPrint(AxNode* axNode);
    void ax_LayerColorFunc(AxNode* axNode);
    void ax_LayerColorSettings(AxNode* axNode);
    void ax_LayerColorProperties(AxNode* axNode);
    //---
    //--- ax_LayerGradient
    void ax_LayerGradientPrint(AxNode* axNode);
    void ax_LayerGradientFunc(AxNode* axNode);
    void ax_LayerGradientSettings(AxNode* axNode);
    void ax_LayerGradientProperties(AxNode* axNode);
    //---
    //--- ax_LayerMultiplex
    void ax_LayerMultiplexPrint(AxNode* axNode);
    void ax_LayerMultiplexFunc(AxNode* axNode);
    void ax_LayerMultiplexSettings(AxNode* axNode);
    void ax_LayerMultiplexProperties(AxNode* axNode);
    //---
    //--- ax_LayerRadialGradient
    void ax_LayerRadialGradientPrint(AxNode* axNode);
    void ax_LayerRadialGradientFunc(AxNode* axNode);
    void ax_LayerRadialGradientSettings(AxNode* axNode);
    void ax_LayerRadialGradientProperties(AxNode* axNode);
    //---
    //--- ax_Menu
    void ax_MenuPrint(AxNode* axNode);
    void ax_MenuFunc(AxNode* axNode);
    void ax_MenuSettings(AxNode* axNode);
    void ax_MenuProperties(AxNode* axNode);
    //---
    //--- ax_MenuItemFont
    void ax_MenuItemFontPrint(AxNode* axNode);
    void ax_MenuItemFontFunc(AxNode* axNode);
    void ax_MenuItemFontSettings(AxNode* axNode);
    void ax_MenuItemFontProperties(AxNode* axNode);
    //---
    //--- ax_MenuItemImage
    void ax_MenuItemImagePrint(AxNode* axNode);
    void ax_MenuItemImageFunc(AxNode* axNode);
    void ax_MenuItemImageSettings(AxNode* axNode);
    void ax_MenuItemImageProperties(AxNode* axNode);
    //---
    //--- ax_MenuItemLabel
    void ax_MenuItemLabelPrint(AxNode* axNode);
    void ax_MenuItemLabelFunc(AxNode* axNode);
    void ax_MenuItemLabelSettings(AxNode* axNode);
    void ax_MenuItemLabelProperties(AxNode* axNode);
    //---
    //--- ax_MenuItemSprite
    void ax_MenuItemSpritePrint(AxNode* axNode);
    void ax_MenuItemSpriteFunc(AxNode* axNode);
    void ax_MenuItemSpriteSettings(AxNode* axNode);
    void ax_MenuItemSpriteProperties(AxNode* axNode);
    //---
    //--- ax_MenuItemToggle
    void ax_MenuItemTogglePrint(AxNode* axNode);
    void ax_MenuItemToggleFunc(AxNode* axNode);
    void ax_MenuItemToggleSettings(AxNode* axNode);
    void ax_MenuItemToggleProperties(AxNode* axNode);
    //---
    //--- ax_MeshRenderer
    void ax_MeshRendererPrint(AxNode* axNode);
    void ax_MeshRendererFunc(AxNode* axNode);
    void ax_MeshRendererSettings(AxNode* axNode);
    void ax_MeshRendererProperties(AxNode* axNode);
    //---
    //--- ax_MotionStreak
    void ax_MotionStreakPrint(AxNode* axNode);
    void ax_MotionStreakFunc(AxNode* axNode);
    void ax_MotionStreakSettings(AxNode* axNode);
    void ax_MotionStreakProperties(AxNode* axNode);
    //---
    //--- ax_MotionStreak3D
    void ax_MotionStreak3DPrint(AxNode* axNode);
    void ax_MotionStreak3DFunc(AxNode* axNode);
    void ax_MotionStreak3DSettings(AxNode* axNode);
    void ax_MotionStreak3DProperties(AxNode* axNode);
    //---
    //--- ax_Node
    void ax_NodePrint(AxNode* axNode);
    void ax_NodeFunc(AxNode* axNode);
    void ax_NodeSettings(AxNode* axNode);
    void ax_NodeProperties(AxNode* axNode);
    //---
    //--- ax_NodeGrid
    void ax_NodeGridPrint(AxNode* axNode);
    void ax_NodeGridFunc(AxNode* axNode);
    void ax_NodeGridSettings(AxNode* axNode);
    void ax_NodeGridProperties(AxNode* axNode);
    //---
    //--- ax_ParallaxNode
    void ax_ParallaxNodePrint(AxNode* axNode);
    void ax_ParallaxNodeFunc(AxNode* axNode);
    void ax_ParallaxNodeSettings(AxNode* axNode);
    void ax_ParallaxNodeProperties(AxNode* axNode);
    //---
    //--- ax_ParticleBatchNode
    void ax_ParticleBatchNodePrint(AxNode* axNode);
    void ax_ParticleBatchNodeFunc(AxNode* axNode);
    void ax_ParticleBatchNodeSettings(AxNode* axNode);
    void ax_ParticleBatchNodeProperties(AxNode* axNode);
    //---
    //--- ax_ParticleExplosion
    void ax_ParticleExplosionPrint(AxNode* axNode);
    void ax_ParticleExplosionFunc(AxNode* axNode);
    void ax_ParticleExplosionSettings(AxNode* axNode);
    void ax_ParticleExplosionProperties(AxNode* axNode);
    //---
    //--- ax_ParticleFire
    void ax_ParticleFirePrint(AxNode* axNode);
    void ax_ParticleFireFunc(AxNode* axNode);
    void ax_ParticleFireSettings(AxNode* axNode);
    void ax_ParticleFireProperties(AxNode* axNode);
    //---
    //--- ax_ParticleFireworks
    void ax_ParticleFireworksPrint(AxNode* axNode);
    void ax_ParticleFireworksFunc(AxNode* axNode);
    void ax_ParticleFireworksSettings(AxNode* axNode);
    void ax_ParticleFireworksProperties(AxNode* axNode);
    //---
    //--- ax_ParticleFlower
    void ax_ParticleFlowerPrint(AxNode* axNode);
    void ax_ParticleFlowerFunc(AxNode* axNode);
    void ax_ParticleFlowerSettings(AxNode* axNode);
    void ax_ParticleFlowerProperties(AxNode* axNode);
    //---
    //--- ax_ParticleGalaxy
    void ax_ParticleGalaxyPrint(AxNode* axNode);
    void ax_ParticleGalaxyFunc(AxNode* axNode);
    void ax_ParticleGalaxySettings(AxNode* axNode);
    void ax_ParticleGalaxyProperties(AxNode* axNode);
    //---
    //--- ax_ParticleMeteor
    void ax_ParticleMeteorPrint(AxNode* axNode);
    void ax_ParticleMeteorFunc(AxNode* axNode);
    void ax_ParticleMeteorSettings(AxNode* axNode);
    void ax_ParticleMeteorProperties(AxNode* axNode);
    //---
    //--- ax_ParticleRain
    void ax_ParticleRainPrint(AxNode* axNode);
    void ax_ParticleRainFunc(AxNode* axNode);
    void ax_ParticleRainSettings(AxNode* axNode);
    void ax_ParticleRainProperties(AxNode* axNode);
    //---
    //--- ax_ParticleSmoke
    void ax_ParticleSmokePrint(AxNode* axNode);
    void ax_ParticleSmokeFunc(AxNode* axNode);
    void ax_ParticleSmokeSettings(AxNode* axNode);
    void ax_ParticleSmokeProperties(AxNode* axNode);
    //---
    //--- ax_ParticleSnow
    void ax_ParticleSnowPrint(AxNode* axNode);
    void ax_ParticleSnowFunc(AxNode* axNode);
    void ax_ParticleSnowSettings(AxNode* axNode);
    void ax_ParticleSnowProperties(AxNode* axNode);
    //---
    //--- ax_ParticleSpiral
    void ax_ParticleSpiralPrint(AxNode* axNode);
    void ax_ParticleSpiralFunc(AxNode* axNode);
    void ax_ParticleSpiralSettings(AxNode* axNode);
    void ax_ParticleSpiralProperties(AxNode* axNode);
    //---
    //--- ax_ParticleSun
    void ax_ParticleSunPrint(AxNode* axNode);
    void ax_ParticleSunFunc(AxNode* axNode);
    void ax_ParticleSunSettings(AxNode* axNode);
    void ax_ParticleSunProperties(AxNode* axNode);
    //---
    //--- ax_ParticleSystemQuad
    void ax_ParticleSystemQuadPrint(AxNode* axNode);
    void ax_ParticleSystemQuadFunc(AxNode* axNode);
    void ax_ParticleSystemQuadSettings(AxNode* axNode);
    void ax_ParticleSystemQuadProperties(AxNode* axNode);
    //---
    //--- ax_PointLight
    void ax_PointLightPrint(AxNode* axNode);
    void ax_PointLightFunc(AxNode* axNode);
    void ax_PointLightSettings(AxNode* axNode);
    void ax_PointLightProperties(AxNode* axNode);
    //---
    //--- ax_ProgressTimer
    void ax_ProgressTimerPrint(AxNode* axNode);
    void ax_ProgressTimerFunc(AxNode* axNode);
    void ax_ProgressTimerSettings(AxNode* axNode);
    void ax_ProgressTimerProperties(AxNode* axNode);
    //---
    //--- ax_RenderTexture
    void ax_RenderTexturePrint(AxNode* axNode);
    void ax_RenderTextureFunc(AxNode* axNode);
    void ax_RenderTextureSettings(AxNode* axNode);
    void ax_RenderTextureProperties(AxNode* axNode);
    //---
    //--- ax_Scene
    void ax_ScenePrint(AxNode* axNode);
    void ax_SceneFunc(AxNode* axNode);
    void ax_SceneSettings(AxNode* axNode);
    void ax_SceneProperties(AxNode* axNode);
    //---
    //--- ax_Skybox
    void ax_SkyboxPrint(AxNode* axNode);
    void ax_SkyboxFunc(AxNode* axNode);
    void ax_SkyboxSettings(AxNode* axNode);
    void ax_SkyboxProperties(AxNode* axNode);
    //---
    //--- ax_SpotLight
    void ax_SpotLightPrint(AxNode* axNode);
    void ax_SpotLightFunc(AxNode* axNode);
    void ax_SpotLightSettings(AxNode* axNode);
    void ax_SpotLightProperties(AxNode* axNode);
    //---
    //--- ax_Sprite
    void ax_SpritePrint(AxNode* axNode);
    void ax_SpriteFunc(AxNode* axNode);
    void ax_SpriteSettings(AxNode* axNode);
    void ax_SpriteProperties(AxNode* axNode);
    //---
    //--- ax_SpriteBatchNode
    void ax_SpriteBatchNodePrint(AxNode* axNode);
    void ax_SpriteBatchNodeFunc(AxNode* axNode);
    void ax_SpriteBatchNodeSettings(AxNode* axNode);
    void ax_SpriteBatchNodeProperties(AxNode* axNode);
    //---
    //--- ax_Terrain
    void ax_TerrainPrint(AxNode* axNode);
    void ax_TerrainFunc(AxNode* axNode);
    void ax_TerrainSettings(AxNode* axNode);
    void ax_TerrainProperties(AxNode* axNode);
    //---
    //--- ax_TextFieldTTF
    void ax_TextFieldTTFPrint(AxNode* axNode);
    void ax_TextFieldTTFFunc(AxNode* axNode);
    void ax_TextFieldTTFSettings(AxNode* axNode);
    void ax_TextFieldTTFProperties(AxNode* axNode);
    //---
    //--- ax_TileMapAtlas
    void ax_TileMapAtlasPrint(AxNode* axNode);
    void ax_TileMapAtlasFunc(AxNode* axNode);
    void ax_TileMapAtlasSettings(AxNode* axNode);
    void ax_TileMapAtlasProperties(AxNode* axNode);
    //---
    //--- ax_ui_Button
    void ax_ui_ButtonPrint(AxNode* axNode);
    void ax_ui_ButtonFunc(AxNode* axNode);
    void ax_ui_ButtonSettings(AxNode* axNode);
    void ax_ui_ButtonProperties(AxNode* axNode);
    //---
    //--- ax_ui_CheckBox
    void ax_ui_CheckBoxPrint(AxNode* axNode);
    void ax_ui_CheckBoxFunc(AxNode* axNode);
    void ax_ui_CheckBoxSettings(AxNode* axNode);
    void ax_ui_CheckBoxProperties(AxNode* axNode);
    //---
    //--- ax_ui_EditBox
    void ax_ui_EditBoxPrint(AxNode* axNode);
    void ax_ui_EditBoxFunc(AxNode* axNode);
    void ax_ui_EditBoxSettings(AxNode* axNode);
    void ax_ui_EditBoxProperties(AxNode* axNode);
    //---
    //--- ax_ui_HBox
    void ax_ui_HBoxPrint(AxNode* axNode);
    void ax_ui_HBoxFunc(AxNode* axNode);
    void ax_ui_HBoxSettings(AxNode* axNode);
    void ax_ui_HBoxProperties(AxNode* axNode);
    //---
    //--- ax_ui_ImageView
    void ax_ui_ImageViewPrint(AxNode* axNode);
    void ax_ui_ImageViewFunc(AxNode* axNode);
    void ax_ui_ImageViewSettings(AxNode* axNode);
    void ax_ui_ImageViewProperties(AxNode* axNode);
    //---
    //--- ax_ui_Layout
    void ax_ui_LayoutPrint(AxNode* axNode);
    void ax_ui_LayoutFunc(AxNode* axNode);
    void ax_ui_LayoutSettings(AxNode* axNode);
    void ax_ui_LayoutProperties(AxNode* axNode);
    //---
    //--- ax_ui_ListView
    void ax_ui_ListViewPrint(AxNode* axNode);
    void ax_ui_ListViewFunc(AxNode* axNode);
    void ax_ui_ListViewSettings(AxNode* axNode);
    void ax_ui_ListViewProperties(AxNode* axNode);
    //---
    //--- ax_ui_LoadingBar
    void ax_ui_LoadingBarPrint(AxNode* axNode);
    void ax_ui_LoadingBarFunc(AxNode* axNode);
    void ax_ui_LoadingBarSettings(AxNode* axNode);
    void ax_ui_LoadingBarProperties(AxNode* axNode);
    //---
    //--- ax_ui_MediaPlayer
    void ax_ui_MediaPlayerPrint(AxNode* axNode);
    void ax_ui_MediaPlayerFunc(AxNode* axNode);
    void ax_ui_MediaPlayerSettings(AxNode* axNode);
    void ax_ui_MediaPlayerProperties(AxNode* axNode);
    //---
    //--- ax_ui_PageView
    void ax_ui_PageViewPrint(AxNode* axNode);
    void ax_ui_PageViewFunc(AxNode* axNode);
    void ax_ui_PageViewSettings(AxNode* axNode);
    void ax_ui_PageViewProperties(AxNode* axNode);
    //---
    //--- ax_ui_RadioButton
    void ax_ui_RadioButtonPrint(AxNode* axNode);
    void ax_ui_RadioButtonFunc(AxNode* axNode);
    void ax_ui_RadioButtonSettings(AxNode* axNode);
    void ax_ui_RadioButtonProperties(AxNode* axNode);
    //---
    //--- ax_ui_RadioButtonGroup
    void ax_ui_RadioButtonGroupPrint(AxNode* axNode);
    void ax_ui_RadioButtonGroupFunc(AxNode* axNode);
    void ax_ui_RadioButtonGroupSettings(AxNode* axNode);
    void ax_ui_RadioButtonGroupProperties(AxNode* axNode);
    //---
    //--- ax_ui_RichText
    void ax_ui_RichTextPrint(AxNode* axNode);
    void ax_ui_RichTextFunc(AxNode* axNode);
    void ax_ui_RichTextSettings(AxNode* axNode);
    void ax_ui_RichTextProperties(AxNode* axNode);
    //---
    //--- ax_ui_Scale9Sprite
    void ax_ui_Scale9SpritePrint(AxNode* axNode);
    void ax_ui_Scale9SpriteFunc(AxNode* axNode);
    void ax_ui_Scale9SpriteSettings(AxNode* axNode);
    void ax_ui_Scale9SpriteProperties(AxNode* axNode);
    //---
    //--- ax_ui_ScrollView
    void ax_ui_ScrollViewPrint(AxNode* axNode);
    void ax_ui_ScrollViewFunc(AxNode* axNode);
    void ax_ui_ScrollViewSettings(AxNode* axNode);
    void ax_ui_ScrollViewProperties(AxNode* axNode);
    //---
    //--- ax_ui_Slider
    void ax_ui_SliderPrint(AxNode* axNode);
    void ax_ui_SliderFunc(AxNode* axNode);
    void ax_ui_SliderSettings(AxNode* axNode);
    void ax_ui_SliderProperties(AxNode* axNode);
    //---
    //--- ax_ui_TabControl
    void ax_ui_TabControlPrint(AxNode* axNode);
    void ax_ui_TabControlFunc(AxNode* axNode);
    void ax_ui_TabControlSettings(AxNode* axNode);
    void ax_ui_TabControlProperties(AxNode* axNode);
    //---
    //--- ax_ui_Text
    void ax_ui_TextPrint(AxNode* axNode);
    void ax_ui_TextFunc(AxNode* axNode);
    void ax_ui_TextSettings(AxNode* axNode);
    void ax_ui_TextProperties(AxNode* axNode);
    //---
    //--- ax_ui_TextAtlas
    void ax_ui_TextAtlasPrint(AxNode* axNode);
    void ax_ui_TextAtlasFunc(AxNode* axNode);
    void ax_ui_TextAtlasSettings(AxNode* axNode);
    void ax_ui_TextAtlasProperties(AxNode* axNode);
    //---
    //--- ax_ui_TextBMFont
    void ax_ui_TextBMFontPrint(AxNode* axNode);
    void ax_ui_TextBMFontFunc(AxNode* axNode);
    void ax_ui_TextBMFontSettings(AxNode* axNode);
    void ax_ui_TextBMFontProperties(AxNode* axNode);
    //---
    //--- ax_ui_TextField
    void ax_ui_TextFieldPrint(AxNode* axNode);
    void ax_ui_TextFieldFunc(AxNode* axNode);
    void ax_ui_TextFieldSettings(AxNode* axNode);
    void ax_ui_TextFieldProperties(AxNode* axNode);
    //---
    //--- ax_ui_VBox
    void ax_ui_VBoxPrint(AxNode* axNode);
    void ax_ui_VBoxFunc(AxNode* axNode);
    void ax_ui_VBoxSettings(AxNode* axNode);
    void ax_ui_VBoxProperties(AxNode* axNode);
    //---
    //--- ax_ui_WebView
    void ax_ui_WebViewPrint(AxNode* axNode);
    void ax_ui_WebViewFunc(AxNode* axNode);
    void ax_ui_WebViewSettings(AxNode* axNode);
    void ax_ui_WebViewProperties(AxNode* axNode);
    //---
    //--- ax_ui_Widget
    void ax_ui_WidgetPrint(AxNode* axNode);
    void ax_ui_WidgetFunc(AxNode* axNode);
    void ax_ui_WidgetSettings(AxNode* axNode);
    void ax_ui_WidgetProperties(AxNode* axNode);
    //---
    //--- spine_SkeletonAnimation
    void spine_SkeletonAnimationPrint(AxNode* axNode);
    void spine_SkeletonAnimationFunc(AxNode* axNode);
    void spine_SkeletonAnimationSettings(AxNode* axNode);
    void spine_SkeletonAnimationProperties(AxNode* axNode);
    //---
    //--- spine_SkeletonRenderer
    void spine_SkeletonRendererPrint(AxNode* axNode);
    void spine_SkeletonRendererFunc(AxNode* axNode);
    void spine_SkeletonRendererSettings(AxNode* axNode);
    void spine_SkeletonRendererProperties(AxNode* axNode);
    //---
    void globalSettings(AxNode* axNode, int iNr);
    void globalFunc(AxNode* axNode, int iNr);
    void globalProperties(AxNode* axNode, int iNr);
    void globalPrint(AxNode* axNode, int iNr);


    AxNode* _selectedAxNode;  // selected Node
    ax::Node* _nodeOrginal;
    ax::Node* _selObj;

    ax::DrawNode* _drawNode;
    ax::DrawNode* _drawNodeCrosshair;
    ax::Color _drawNodeColor       = ax::Color(200, 255, 200, 200);
    ax::Color32 _selectObjectColor = ax::Color32::red;
    ax::Color _orginalObjectColor;
    std::vector<AxNode*> axNodeList;
    int deleteNode      = -1;
    int cloneNode       = -1;
    bool add2Root       = true;
    bool showProperties = true;
    bool showTree       = false;
    float scaleStep     = 0.2f;
    float rotationStep  = 60.0f;
    bool saveInitial    = true;
    bool screenMiddle   = true;
    bool logActions     = false;

    bool showAssets = false;
    std::string currentLEDir;

    // Set up initial directory
  //  fs::path currentDir = fs::path(".\\images");



    //   std::vector<fairygui::GObject*> _fairyList;
    std::vector<ax::Node*> _watchNodeList;  // debugger

    //  int _nodeListPos = 1;
    ax::Vec2 mousePosition;

    std::map<std::string, int> map;  // m{{"CPU", 10}, {"GPU", 15}, {"RAM", 20}};

    // grid
    ax::DrawNode* _drawNodeGrid;
    Grid grid;

    std::vector<callbackStruct> functionCalls;

    bool debugViewLE = true;

    bool ctrlPresses = false;

    bool axmolCPPVersion = true;  // true = 3.x, false = 2.x

    // spines
    //  float spineVersion = 4.2f;
    //  if (spineVersion == 4.2f)
    //{ // 4.2

    //spine::SkeletonAnimation* spineSkeletonAnimation;
    //spine::Vector<spine::Animation*> anim;
    //  }

    // bezierPath
    //  bool BezierPath::bezierPathClosed = false;
    //BezierPath bezierPath;

    //// spritePath
    //SpritePath spritePath;

    //   static ExampleAssetsBrowser assets_browser;

    b2WorldId world{};
    bool physics = false;

private:
    //  static const char s_PlayNormal[]

    void cleanup();
    void mainLoop();

    void drawProperties();
    //  void update(float dt);

    //  ax::RefPtr<ax::Node> _selected_node = nullptr;
    ax::Scene* _target = nullptr;

    //   std::unordered_map<std::string, std::unique_ptr<InspectPropertyHandler>> _propertyHandlers;
    RefPtr<CustomEventListener> _beforeNewSceneEventListener;
    RefPtr<CustomEventListener> _afterNewSceneEventListener;

    // Director* _director               = Director::getInstance();
    // EventDispatcher* _eventDispatcher = _director->getEventDispatcher();

    // touches
    // void onTouchesBegan(const std::vector<ax::Touch*>& touches, ax::Event* event);
    // void onTouchesMoved(const std::vector<ax::Touch*>& touches, ax::Event* event);
    // void onTouchesEnded(const std::vector<ax::Touch*>& touches, ax::Event* event);

    // mouse (routed through the engine's unified pointer input)
    bool onMouseDown(ax::PointerEvent* event);
    bool onMouseUp(ax::PointerEvent* event);
    bool onMouseMove(ax::PointerEvent* event);
    bool onMouseScroll(ax::PointerEvent* event);

    // Keyboard
    void onKeyPressed(ax::KeyboardEvent* event);
    void onKeyReleased(ax::KeyboardEvent* event);

    bool rotateOnly;
    bool scaleOnly;
    bool moveXonly;
    bool moveYonly;
    bool keyMINUSisPressed;
    bool keyPLUSisPressed;
    bool keySPACEisPressed;
    bool keyDELETEisPressed;
    bool keyINSERTisPressed;

    
    bool scanNodeTreeAgain = true;

    ax::Vec2 posCrosshair;

    ax::Vec2 _visibleSize;
    ax::Vec2 _origin;
    Director* _director;
    EventDispatcher* _eventDispatcher;
    ax::Vec2 _windowSize;
    ax::Vec2 _center;

    bool _autoAddToScenes = true;
    std::string _fontPath;
    float _fontSize;
    std::string scene = "MainScene";

    std::string versionLiveEditor = "v0.9 alpha";
    std::string outCPP;
    std::string outHPP;
    std::string outPHPP;
   // std::vector<std::string> extensions;


    bool resetCounters = false;
};

NS_AX_EXT_END
