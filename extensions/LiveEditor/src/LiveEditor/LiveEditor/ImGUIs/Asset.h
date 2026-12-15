#ifndef ASSET_H
#define ASSET_H

#include "LiveEditor.h"
#include "imgui_internal.h"
#include "ImGuiPresenter.h"
#include "axmol/axmol.h"

#include <string>
#include <filesystem>
#include <iostream>
#include <vector>

namespace fs = std::filesystem;

constexpr int SCREEN_WIDTH = 800;
constexpr int SCREEN_HEIGHT = 450;
#define WINDOW_TITLE "::Asset Browser"

typedef std::tuple<std::string, ax::Texture2D*> preview_item_t;
typedef std::tuple<std::string, ax::Sprite*> preview_item_plist;


//extern std::vector<preview_item_t> folderPreviewItems;
extern fs::path currentDir;
extern std::string selectedFile;
extern std::string  selectedFileProperty;
extern std::vector<std::string> extensions;



//extern enum ax::extension::LiveEditor::AssetType assetType;

extern ImGuiIO* io;

void Init();
void Render();
void Close();
void Dock();
void ConfigureDockLayout(ImGuiID dockspace_id);
void AssetViewer();
void PreviewFolder();
void FileBrowser();
void on_folder_change(const fs::path& path);
void render_item_preview();
void scanFolder(fs::path currentDir);

#endif // ASSET_H
