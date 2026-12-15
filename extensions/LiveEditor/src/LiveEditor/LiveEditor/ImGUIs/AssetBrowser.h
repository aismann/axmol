#pragma once
#include "imgui_internal.h"
#include "ImGuiPresenter.h"
#include "axmol/axmol.h"
#include "axmol/audio/AudioEngine.h"

#include <string>
#include <filesystem>
#include <iostream>
#include <vector>

namespace fs = std::filesystem;
//
//constexpr int SCREEN_WIDTH = 800;
//constexpr int SCREEN_HEIGHT = 450;

//namespace AssetBrowser
class AssetBrowser : public ax::Node
{
public:

#define WINDOW_TITLE "::Asset Browser"

    typedef std::tuple<std::string, ax::Texture2D*> preview_item_t;
    typedef std::tuple<std::string, ax::Sprite*> preview_item_plist;


    void Init();
    void Render();
    void Close();
    void Dock();
    void ConfigureDockLayout(ImGuiID dockspace_id);
    std::string getSelectedFile();
    void AssetViewer();
    void PreviewFolder();
    void FileBrowser();
    void on_folder_change(const fs::path& path);
    void render_item_preview();
    void showItems();
    void on_file_select();
    bool isImageExtension(const fs::path& ext);
    bool isSoundExtension(const fs::path& ext);
    bool isFontExtension(const fs::path& ext);
    std::string getImagePath();

    std::vector<preview_item_t> folderPreviewItems;
    fs::path currentDir;
    std::string selectedFile;
    std::string  selectedFileProperty;
    std::vector<std::string> extensions;
    ImGuiIO* io;
};
