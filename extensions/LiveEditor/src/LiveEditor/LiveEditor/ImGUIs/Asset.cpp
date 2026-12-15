#include "Asset.h"
#include "axmol/axmol.h"

// RenderTexture2D selectedTexture2D;
ax::Texture2D* selectedTexture2D;
ax::Texture2D* selectedTexture2DAsset;
std::vector<preview_item_t> folderPreviewItems;

// Set up initial directory
fs::path currentDir = fs::path(".");

std::string selectedFile;
std::string selectedFileProperty;
std::vector<std::string> extensions;

ImGuiIO* io;

static std::string ext = ".png";

enum AssetType
{
    image,
    audio,
    font,
} assetType;

float width;
float height;

void showItems()
{
    for (preview_item_t& item : folderPreviewItems)
    {
        const auto& [path, texture] = item;
        if (texture)
        {
            ImTextureID texID = (ImTextureID)(intptr_t)texture;  // std::get<1>(item);
            ImGui::PushID(texID);
            bool ret = ImGui::ImageButton("", texID, ImVec2(width, height));
            ImGui::PopID();
        }
        else
        {
            ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "Error loading preview");
        }
    }
}

void scanFolder(fs::path scanDir)
{
    if (currentDir == scanDir)
    {
        return;
    }
    currentDir == scanDir;

    folderPreviewItems.clear();
    for (const fs::directory_entry& entry : fs::directory_iterator(currentDir))
    {
        //   for (auto ext : extensions)
        {
            ax::Texture2D* texture = nullptr;
            if (!entry.is_directory() && entry.path().extension() == ext)
            {

                if (assetType == AssetType::image)
                {
                    auto texture = ax::Director::getInstance()->getTextureCache()->addImage(entry.path().string());
                }
            }
            folderPreviewItems.emplace_back(std::make_tuple(entry.path().string(), texture));
        }
    }
}

void Init()
{
    // Enable docking in ImGui
    selectedFileProperty.clear();
    assetType = AssetType::image;

    io = &ImGui::GetIO();
    io->ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    scanFolder(currentDir);
    on_folder_change(currentDir);
}

void Dock()
{
    static bool firstTimeDock   = true;
    static ImGuiID dockspace_id = ImGui::GetID("MyDockSpace");

    // ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(io->DisplaySize);

    ImGuiWindowFlags dockWindowFlags = ImGuiWindowFlags_AlwaysAutoResize;  //
    // ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
    //     ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoDocking;

    ImGui::Begin("::Asset Browser", nullptr, dockWindowFlags);

    ImGuiDockNodeFlags dockFlags = ImGuiDockNodeFlags_PassthruCentralNode;
    ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f), dockFlags);

    if (firstTimeDock)
    {
        ConfigureDockLayout(dockspace_id);
        firstTimeDock = false;
    }

    ImGui::End();
}

void ConfigureDockLayout(ImGuiID dockspace_id)
{
    ImGui::DockBuilderRemoveNode(dockspace_id);  // Clear previous layout
    ImGui::DockBuilderAddNode(dockspace_id, ImGuiDockNodeFlags_DockSpace);
    ImGui::DockBuilderSetNodeSize(dockspace_id, io->DisplaySize);

    // Split dockspace into left and right nodes with 70/30 ratio
    ImGuiID dock_left, dock_right;
    ImGui::DockBuilderSplitNode(dockspace_id, ImGuiDir_Left, 0.7f, &dock_left, &dock_right);

    // Split left node vertically into asset view (top) and folder preview (bottom)
    ImGuiID dock_asset, dock_folder;
    ImGui::DockBuilderSplitNode(dock_left, ImGuiDir_Up, 0.5f, &dock_asset, &dock_folder);

    // Dock windows to their respective areas
    ImGui::DockBuilderDockWindow("Asset View", dock_asset);
    ImGui::DockBuilderDockWindow("Folder Preview", dock_folder);
    ImGui::DockBuilderDockWindow("Directory Browser", dock_right);

    ImGui::DockBuilderFinish(dockspace_id);
}

void AssetViewer()
{
    ImGui::Begin("Asset View");

    if (!selectedTexture2DAsset)
    {
        ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "No file selected.");
    }
    else
    {
        ImGui::Text("Selected File: %s", selectedFile.c_str());

        // ImVec2 spaceAvailable = ImGui::GetContentRegionAvail();
        // float width           = selectedTexture2D->getContentSize().width;
        // float height          = selectedTexture2D->getContentSize().height;
        float delta = 2;
        //
        //// Only resize render texture when needed to avoid performance issues
        // if (height > static_cast<int>(spaceAvailable.y) || width > static_cast<int>(spaceAvailable.x))
        //{
        //     delta = 1;//fmaxf(spaceAvailable.x / width, spaceAvailable.y / height);
        // }

        if (selectedTexture2DAsset)
        {
            ImTextureID texID = (ImTextureID)(intptr_t)selectedTexture2DAsset;
            ImGui::PushID(texID);
            bool ret = ImGui::ImageButton("", texID,
                                          ImVec2(selectedTexture2DAsset->getContentSize().width * delta,
                                                 selectedTexture2DAsset->getContentSize().height * delta));

            if (ret)
            {
                selectedFileProperty = selectedFile;
                selectedFile.clear();
                selectedTexture2D = nullptr;
                //    selectedTexture2DAsset = nullptr;
            }

            ImGui::PopID();
        }
        else
        {
            ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "Error loading preview");
        }
    }
    ImGui::End();
}

void PreviewFolder()
{
    ImGui::Begin("Folder Preview");
    //    ImGui::TextColored(ImVec4(0.2f, 0.6f, 1.0f, 1.0f), "Folder: %s", currentDir.string().c_str());
    ImGui::Separator();

    ImVec2 spaceAvailable       = ImGui::GetContentRegionAvail();
    float availableWidth        = ImGui::GetContentRegionAvail().x;
    constexpr float itemSize    = 64.0f;
    constexpr float itemSpacing = 8.0f;
    float itemTotalWidth        = itemSize + itemSpacing;

    // Calculate the number of items per row
    int itemsPerRow = std::max(1, static_cast<int>(availableWidth / itemTotalWidth));

    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(itemSpacing, itemSpacing));

    for (size_t i = 0; i < folderPreviewItems.size(); i++)
    {
        const auto& [path, texture] = folderPreviewItems[i];
        std::string name            = fs::path(path).filename().string();

        ImGui::BeginGroup();

        if (texture)
        {
            float width  = texture->getContentSize().width;
            float height = texture->getContentSize().height;
            float delta  = fmaxf(width / itemSize, height / itemSize);

            ImTextureID texID = (ImTextureID)(intptr_t)texture;
            ImGui::PushID(texID);
            bool ret = ImGui::ImageButton("", texID, ImVec2(width / delta, height / delta));
            if (ret)
            {
                selectedFile           = name.c_str();
                selectedTexture2DAsset = selectedTexture2D;
            }
            ImGui::PopID();
        }

        // Truncate label if too wide
        std::string displayName = name;
        if (ImGui::CalcTextSize(displayName.c_str()).x > itemSize)
        {
            displayName = displayName.substr(0, 8) + "..";
        }
        float textWidth = ImGui::CalcTextSize(displayName.c_str()).x;
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (itemSize - textWidth) * 0.5f);
        ImGui::TextWrapped("%s", displayName.c_str());
        ImGui::EndGroup();

        if (ImGui::IsItemHovered())
        {
            ImGui::BeginTooltip();
            ImGui::Text("%s", name.c_str());
            ImGui::EndTooltip();

            selectedTexture2D = texture;
        }
        // Row wrapping logic
        if ((i + 1) % itemsPerRow != 0 && i < folderPreviewItems.size() - 1)
        {
            ImGui::SameLine();
        }
    }

    // switch (assetType)
    //{
    // case image:
    //{
    //     for (size_t i = 0; i < folderPreviewItems.size(); i++)
    //     {
    //         const auto& [path, texture] = folderPreviewItems[i];
    //         std::string name            = fs::path(path).filename().string();

    //        ImGui::BeginGroup();

    //        if (texture)
    //        {
    //            float width  = texture->getContentSize().width;
    //            float height = texture->getContentSize().height;
    //            float delta  = fmaxf(width / itemSize, height / itemSize);

    //            ImTextureID texID = (ImTextureID)(intptr_t)texture;
    //            ImGui::PushID(texID);
    //            bool ret = ImGui::ImageButton("", texID, ImVec2(width / delta, height / delta));
    //            if (ret)
    //            {
    //                selectedFile           = name.c_str();
    //                selectedTexture2DAsset = selectedTexture2D;
    //            }
    //            ImGui::PopID();
    //        }

    //        // Truncate label if too wide
    //        std::string displayName = name;
    //        if (ImGui::CalcTextSize(displayName.c_str()).x > itemSize)
    //        {
    //            displayName = displayName.substr(0, 8) + "..";
    //        }
    //        float textWidth = ImGui::CalcTextSize(displayName.c_str()).x;
    //        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (itemSize - textWidth) * 0.5f);
    //        ImGui::TextWrapped("%s", displayName.c_str());
    //        ImGui::EndGroup();

    //        if (ImGui::IsItemHovered())
    //        {
    //            ImGui::BeginTooltip();
    //            ImGui::Text("%s", name.c_str());
    //            ImGui::EndTooltip();

    //            selectedTexture2D = texture;
    //        }
    //        // Row wrapping logic
    //        if ((i + 1) % itemsPerRow != 0 && i < folderPreviewItems.size() - 1)
    //        {
    //            ImGui::SameLine();
    //        }
    //    }
    //    break;
    //}

    // case audio:
    //{
    //     for (size_t i = 0; i < folderPreviewItems.size(); i++)
    //     {
    //         const auto& [path, texture] = folderPreviewItems[i];
    //         std::string name            = fs::path(path).filename().string();

    //        // ImGui::BeginGroup();

    //        // if (texture)
    //        //{
    //        //     float width  = texture->getContentSize().width;
    //        //     float height = texture->getContentSize().height;
    //        //     float delta  = fmaxf(width / itemSize, height / itemSize);

    //        //    ImTextureID texID = (ImTextureID)(intptr_t)texture;
    //        //    ImGui::PushID(texID);
    //        //    bool ret = ImGui::ImageButton("", texID, ImVec2(width / delta, height / delta));
    //        //    if (ret)
    //        //    {
    //        //        selectedFile           = name.c_str();
    //        //        selectedTexture2DAsset = selectedTexture2D;
    //        //    }
    //        //    ImGui::PopID();
    //        //}

    //        //// Truncate label if too wide
    //        // std::string displayName = name;
    //        // if (ImGui::CalcTextSize(displayName.c_str()).x > itemSize)
    //        //{
    //        //     displayName = displayName.substr(0, 8) + "..";
    //        // }
    //        // float textWidth = ImGui::CalcTextSize(displayName.c_str()).x;
    //        // ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (itemSize - textWidth) * 0.5f);
    //        // ImGui::TextWrapped("%s", displayName.c_str());
    //        // ImGui::EndGroup();

    //        // if (ImGui::IsItemHovered())
    //        //{
    //        //     ImGui::BeginTooltip();
    //        //     ImGui::Text("%s", name.c_str());
    //        //     ImGui::EndTooltip();

    //        //    selectedTexture2D = texture;
    //        //}
    //        //// Row wrapping logic
    //        // if ((i + 1) % itemsPerRow != 0 && i < folderPreviewItems.size() - 1)
    //        //{
    //        //     ImGui::SameLine();
    //        // }
    //    }
    //    break;
    //}

    // case font:
    //{
    //     break;
    // }

    // default:
    //     break;
    // }

    ImGui::PopStyleVar();
    ImGui::End();
}

void FileBrowser()
{
    ImGui::Begin("Directory Browser");

    //    void ShowTabs()
    {
        if (ImGui::BeginTabBar("MyTabBar"))
        {

            if (ImGui::BeginTabItem("Images"))
            {
                assetType = AssetType::image;
                ext       = ".png";
                //          ImGui::Text("This is Tab 1");
                ImGui::EndTabItem();
            }
            ImGui::BeginDisabled();
            if (ImGui::BeginTabItem("Audio"))
            {
                assetType = AssetType::audio;
                ext       = ".mp3";
                //        ImGui::Text("This is Tab 2");
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Fonts"))
            {
                assetType = AssetType::font;
                ext       = ".fnt";
                //        ImGui::Text("This is Tab 3");
                ImGui::EndTabItem();
            }
            ImGui::EndDisabled();
            ImGui::EndTabBar();
        }
    }

    ImGui::Text("Current Directory: %s", currentDir.string().c_str());
    if (ImGui::Button(".."))
    {
        if (currentDir.string().length() > 3)
        {
            currentDir = currentDir.parent_path();
        }
    }
    try
    {
        std::vector<fs::directory_entry> dirs, files;
        for (const fs::directory_entry& entry : fs::directory_iterator(currentDir))
        {
            if (entry.is_directory())
                dirs.push_back(entry);
            else
                files.push_back(entry);
        }

        // Display directories
        for (const fs::directory_entry& dir : dirs)
        {
            if (ImGui::Selectable(dir.path().filename().string().c_str()))
            {
                currentDir = dir.path();
                on_folder_change(dir.path());
            }
        }
    }
    catch (const fs::filesystem_error& e)
    {
        ImGui::TextColored(ImVec4(1, 0, 0, 1), "Error: %s", e.what());
    }
    ImGui::End();
}

void Render()
{
    Dock();
    AssetViewer();
    FileBrowser();
    PreviewFolder();
}

void on_folder_change(const fs::path& path)
{
    currentDir = path;

    folderPreviewItems.clear();

    // Process each .obj file in the new directory
    ax::Texture2D* texture = nullptr;
    for (const fs::directory_entry& entry : fs::directory_iterator(currentDir))
    {
        //
        //      for (auto ext : extensions)
        {
            ax::Texture2D* texture = nullptr;
            if (!entry.is_directory() && entry.path().extension() == ext)
            {
                if (assetType == AssetType::image)
                {
                    texture = ax::Director::getInstance()->getTextureCache()->addImage(entry.path().string());
                    if (texture)
                    {
                        ImTextureID texID = (ImTextureID)(intptr_t)texture;
                        ImGui::PushID(texID);
                        bool ret = ImGui::ImageButton(
                            "", texID,
                            ImVec2(texture->getContentSize().width / 2, texture->getContentSize().height / 2));
                        ImGui::PopID();
                    }
                }
                folderPreviewItems.emplace_back(std::make_tuple(entry.path().string(), texture));
            }
        }
    }
}

void on_file_select()
{
    if (selectedTexture2D)
    {
        ImTextureID texID = (ImTextureID)(intptr_t)selectedTexture2D;
        ImGui::PushID(texID);
        bool ret = ImGui::ImageButton(
            "", texID,
            ImVec2(selectedTexture2D->getContentSize().width / 2, selectedTexture2D->getContentSize().height / 2));
        ImGui::PopID();
    }
}
