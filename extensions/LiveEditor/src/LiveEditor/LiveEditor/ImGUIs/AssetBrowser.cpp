#include "AssetBrowser.h"
#include "axmol/axmol.h"
#include "axmol/renderer/RenderTexturePass.h"
#include "misc/cpp/imgui_stdlib.h"

// RenderTexture2D selectedTexture2D;
ax::Texture2D* selectedTexture2D;
ax::Texture2D* selectedTexture2DAsset;
// std::vector<preview_item_t> folderPreviewItems;

// Set up initial directory
fs::path currentDir = fs::path("/");

std::string selectedFile;
std::string selectedFileProperty;
std::vector<std::string> extensions;

ImGuiIO* io;

static std::string extImages[] = {".png", ".jpg", ".jpeg", ".webp", ".bmp", ".tga", ".svg"};
static std::string extFonts[]  = {".ttf", ".otf", ".ttc", ".fnt"};
static std::string extAudio[]  = {".mp3", ".ogg", ".wav", ".flac", ".m4a", ".caf", ".aac"};

enum AssetType
{
    image,
    audio,
    font,
} assetType;

float width;
float height;

ax::AudioId selectedAudioId  = ax::AudioEngine::INVALID_AUDIO_ID;
bool selectedAudioLoop       = false;
float selectedAudioVolume    = 1.0f;

ax::Label* selectedFontLabel;
ax::RenderTexture* selectedFontTexture;
std::string previewedFontFile;
std::string fontPreviewText = "The quick brown fox jumps over the lazy dog";
float fontPreviewSize       = 48.0f;

// ImGuiPresenter::node() places a live node using the ImGui cursor's absolute screen
// position combined with the running scene's camera, which turned out to depend on
// where the app window sits on the desktop. Baking the label into a plain RenderTexture
// once (here) and displaying that like any other texture avoids that entirely.
static void bakeFontPreviewTexture(ax::Label* label)
{
    if (selectedFontTexture)
    {
        selectedFontTexture->release();
        selectedFontTexture = nullptr;
    }
    if (!label)
        return;

    const auto contentSize = label->getContentSize();
    const int w            = std::max(1, static_cast<int>(std::ceil(contentSize.width)));
    const int h            = std::max(1, static_cast<int>(std::ceil(contentSize.height)));

    auto rt = ax::RenderTexture::create(w, h);
    if (!rt)
        return;

    auto camera = ax::Camera::create();
    camera->configureOrthographicView(ax::Vec2(static_cast<float>(w), static_cast<float>(h)), -1024.0f, 1024.0f);

    label->setPosition(0.0f, 0.0f);

    auto pass = ax::RefPtr<ax::RenderTexturePass>(ax::RenderTexturePass::obtain(rt), tlx::adopt_object);
    pass->begin(camera);
    pass->clear(ax::ClearFlag::COLOR, {.color = ax::Color(0.0f, 0.0f, 0.0f, 0.0f)});
    ax::SceneRenderState renderState(ax::Director::getInstance()->getRenderer(), camera);
    label->visit(renderState, ax::Mat4::identity, ax::Node::FLAGS_TRANSFORM_DIRTY);
    pass->end();

    rt->retain();
    selectedFontTexture = rt;
}

template <size_t N>
static bool matchesExtension(const fs::path& ext, const std::string (&list)[N])
{
    auto s = ext.string();
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return std::tolower(c); });
    for (auto& e : list)
    {
        if (s == e)
            return true;
    }
    return false;
}

std::string AssetBrowser::getImagePath()
{
    return selectedFile;
}

void AssetBrowser::showItems()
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

bool AssetBrowser::isImageExtension(const fs::path& ext)
{
    return matchesExtension(ext, extImages);
}
bool AssetBrowser::isSoundExtension(const fs::path& ext)
{
    return matchesExtension(ext, extAudio);
}
bool AssetBrowser::isFontExtension(const fs::path& ext)
{
    return matchesExtension(ext, extFonts);
}

void AssetBrowser::Init()
{
    selectedFileProperty.clear();
    on_folder_change(currentDir);
}

void AssetBrowser::Dock()
{
    static bool firstTimeDock = true;

    io = &ImGui::GetIO();
    io->ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    static ImGuiID dockspace_id = ImGui::GetID("MyDockSpace");
    // ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(io->DisplaySize);
    ImGuiWindowFlags dockWindowFlags = ImGuiWindowFlags_AlwaysAutoResize;  //
    // ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
    //     ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoDocking;

    if (ImGui::Begin("::Asset Browser", nullptr, dockWindowFlags))
    {
        ImGuiDockNodeFlags dockFlags = ImGuiDockNodeFlags_PassthruCentralNode;
        ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f), dockFlags);

        if (firstTimeDock)
        {
            ConfigureDockLayout(dockspace_id);
            firstTimeDock = false;
        }
    }
    ImGui::End();
}

void AssetBrowser::ConfigureDockLayout(ImGuiID dockspace_id)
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

void AssetBrowser::AssetViewer()
{
    if (ImGui::Begin("Asset View"))
    {
        switch (assetType)
        {
        case AssetType::audio:
        {
            if (selectedFile.empty())
            {
                ImGui::TextColored(ImVec4(1.0f, 0.7f, 0.7f, 1.0f), "No file selected.");
                break;
            }

            std::string displayPath = selectedFile;
            std::replace(displayPath.begin(), displayPath.end(), '\\', '/');
            ImGui::Text("Selected File: %s", displayPath.c_str());

            bool active = selectedAudioId != ax::AudioEngine::INVALID_AUDIO_ID;
            if (!active)
            {
                if (ImGui::Button("Play"))
                {
                    selectedAudioId = ax::AudioEngine::play2d(selectedFile, selectedAudioLoop, selectedAudioVolume);
                    ax::AudioEngine::setFinishCallback(selectedAudioId, [](ax::AudioId finishedId, std::string_view) {
                        if (selectedAudioId == finishedId)
                            selectedAudioId = ax::AudioEngine::INVALID_AUDIO_ID;
                    });
                }
            }
            else
            {
                if (ImGui::Button("Stop"))
                {
                    ax::AudioEngine::stop(selectedAudioId);
                    selectedAudioId = ax::AudioEngine::INVALID_AUDIO_ID;
                }
            }

            ImGui::SameLine();
            if (ImGui::Checkbox("Loop", &selectedAudioLoop) && active)
                ax::AudioEngine::setLoop(selectedAudioId, selectedAudioLoop);

            if (ImGui::SliderFloat("Volume", &selectedAudioVolume, 0.0f, 1.0f) && active)
                ax::AudioEngine::setVolume(selectedAudioId, selectedAudioVolume);

            if (active)
            {
                float duration = ax::AudioEngine::getDuration(selectedAudioId);
                float current  = ax::AudioEngine::getCurrentTime(selectedAudioId);
                if (duration > 0.0f)
                    ImGui::Text("%.1fs / %.1fs", current, duration);
                else
                    ImGui::Text("Loading...");
            }
            break;
        }
        case AssetType::font:
        {
            if (selectedFile.empty())
            {
                ImGui::TextColored(ImVec4(1.0f, 0.7f, 0.7f, 1.0f), "No file selected.");
                break;
            }

            std::string displayPath = selectedFile;
            std::replace(displayPath.begin(), displayPath.end(), '\\', '/');
            ImGui::Text("Selected File: %s", displayPath.c_str());

            std::string ext = fs::path(selectedFile).extension().string();
            try
            {
                auto fileSize = fs::file_size(selectedFile);
                ImGui::Text("Type: %s   Size: %llu bytes", ext.c_str(), static_cast<unsigned long long>(fileSize));
            }
            catch (const fs::filesystem_error&)
            {
                ImGui::Text("Type: %s", ext.c_str());
            }

            std::string lowerExt = ext;
            std::transform(lowerExt.begin(), lowerExt.end(), lowerExt.begin(),
                           [](unsigned char c) { return std::tolower(c); });
            bool isBMFont = lowerExt == ".fnt";

            // BMFont (.fnt) parsing resolves its texture page via
            // FileUtils::fullPathFromRelativeFile(), which looks for the last '/' only;
            // on a backslash-separated Windows path that resolves to no directory at all,
            // so the page texture fails to load. Normalize to forward slashes first.
            std::string normalizedPath = selectedFile;
            std::replace(normalizedPath.begin(), normalizedPath.end(), '\\', '/');

            if (previewedFontFile != selectedFile)
            {
                previewedFontFile = selectedFile;
                if (selectedFontLabel)
                {
                    selectedFontLabel->release();
                    selectedFontLabel = nullptr;
                }

                std::string_view previewText = fontPreviewText.empty() ? " " : std::string_view(fontPreviewText);
                ax::Label* label             = isBMFont
                                                    ? ax::Label::createWithBMFont(normalizedPath, previewText)
                                                    : ax::Label::createWithTTF(previewText, normalizedPath, fontPreviewSize);
                if (label)
                {
                    label->setTextColor(ax::Color32::white);
                    label->setAnchorPoint(ax::Anchors::bottomLeft);
                    label->retain();
                    selectedFontLabel = label;
                }
                bakeFontPreviewTexture(selectedFontLabel);
            }

            ImGui::Separator();
            if (ImGui::InputText("Preview Text", &fontPreviewText) && selectedFontLabel)
            {
                selectedFontLabel->setString(fontPreviewText.empty() ? " " : fontPreviewText);
                bakeFontPreviewTexture(selectedFontLabel);
            }
            ImGui::SameLine();
            ImGui::SetNextItemWidth(120.0f);
            ImGui::BeginDisabled(isBMFont);
            if (ImGui::SliderFloat("Font Size", &fontPreviewSize, 8.0f, 150.0f, "%.0f") && selectedFontLabel &&
                !isBMFont)
            {
                selectedFontLabel->setTTFConfig(ax::TTFConfig(normalizedPath, fontPreviewSize));
                bakeFontPreviewTexture(selectedFontLabel);
            }
            ImGui::EndDisabled();

            ImGui::Separator();
            if (selectedFontTexture)
            {
                ImTextureID texID = (ImTextureID)(intptr_t)selectedFontTexture;
                ImGui::Image(texID, ImVec2(selectedFontTexture->getContentSize().width,
                                           selectedFontTexture->getContentSize().height));
            }
            else
                ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "Error: could not load font for preview");
            break;
        }
        case AssetType::image:
        default:
        {
        if (!selectedTexture2DAsset)
        {
            ImGui::TextColored(ImVec4(1.0f, 0.7f, 0.7f, 1.0f), "No file selected.");
        }
        else
        {
            ImVec2 spaceAvailable = ImGui::GetContentRegionAvail();
            int textureWidth    = 0;
            int textureHeight   = 0;
            float delta           = 2;
            if (selectedTexture2D)
            {
                selectedFile  = selectedTexture2D->getPath();
                textureWidth  = selectedTexture2D->getContentSize().width;
                textureHeight = selectedTexture2D->getContentSize().height;

                std::replace(selectedFile.begin(), selectedFile.end(), '\\', '/');
                ImGui::Text("Selected File: %s (%d, %d)", selectedFile.c_str(), textureWidth, textureHeight);
            }
            else
            {
                selectedTexture2DAsset = nullptr;
                ImGui::Text("Error: Selected File: %s", selectedFile.c_str());  // ToDo: is there a file selected?
            }

            //// Only resize render texture when needed to avoid performance issues
            // if (height > static_cast<int>(spaceAvailable.y) || width > static_cast<int>(spaceAvailable.x))
            //{
            //     delta = 1;//fmaxf(spaceAvailable.x / width, spaceAvailable.y / height);
            // }

            if (selectedTexture2DAsset)
            {
                ImTextureID texID = (ImTextureID)(intptr_t)selectedTexture2DAsset;
                ImGui::PushID(texID);
                textureWidth = selectedTexture2DAsset->getContentSize().width;
                textureHeight = selectedTexture2DAsset->getContentSize().height;
                bool ret = ImGui::ImageButton("", texID, ImVec2(textureWidth * delta, textureHeight * delta));

                if (ImGui::BeginItemTooltip())  // isHover included
                {
                    auto pixelFormat = selectedTexture2DAsset->getPixelFormat();
                    std::string sPixelFormat = "";
                    switch (pixelFormat)
                    {
                    case ax::rhi::PixelFormat::PVRTC4:
                        sPixelFormat = "ax::rhi::PixelFormat::PVRTC4";
                        break;
                    case ax::rhi::PixelFormat::PVRTC4A:
                        sPixelFormat = "ax::rhi::PixelFormat::PVRTC4A";
                        break;
                    case ax::rhi::PixelFormat::PVRTC2:
                        sPixelFormat = "ax::rhi::PixelFormat::PVRTC2";
                        break;
                    case ax::rhi::PixelFormat::PVRTC2A:
                        sPixelFormat = "ax::rhi::PixelFormat::PVRTC2A";
                        break;
                    case ax::rhi::PixelFormat::ETC1:
                        sPixelFormat = "ax::rhi::PixelFormat::ETC1";
                        break;
                    case ax::rhi::PixelFormat::ETC2_RGB:
                        sPixelFormat = "ax::rhi::PixelFormat::ETC2_RGB";
                        break;
                    case ax::rhi::PixelFormat::ETC2_RGBA:
                        sPixelFormat = "ax::rhi::PixelFormat::ETC2_RGBA";
                        break;
                    case ax::rhi::PixelFormat::S3TC_DXT1:
                        sPixelFormat = "ax::rhi::PixelFormat::S3TC_DXT1";
                        break;
                    case ax::rhi::PixelFormat::S3TC_DXT3:
                        sPixelFormat = "ax::rhi::PixelFormat::S3TC_DXT3";
                        break;
                    case ax::rhi::PixelFormat::S3TC_DXT5:
                        sPixelFormat = "ax::rhi::PixelFormat::S3TC_DXT5";
                        break;
                    case ax::rhi::PixelFormat::ATC_RGB:
                        sPixelFormat = "ax::rhi::PixelFormat::ATC_RGB";
                        break;
                    case ax::rhi::PixelFormat::ATC_EXPLICIT_ALPHA:
                        sPixelFormat = "ax::rhi::PixelFormat::ATC_EXPLICIT_ALPHA";
                        break;
                    case ax::rhi::PixelFormat::ATC_INTERPOLATED_ALPHA:
                        sPixelFormat = "ax::rhi::PixelFormat::ATC_INTERPOLATED_ALPHA";
                        break;
                    case ax::rhi::PixelFormat::ASTC4x4:
                        sPixelFormat = "ax::rhi::PixelFormat::ASTC4x4";
                        break;
                    case ax::rhi::PixelFormat::ASTC5x5:
                        sPixelFormat = "ax::rhi::PixelFormat::ASTC5x5";
                        break;
                    case ax::rhi::PixelFormat::ASTC6x6:
                        sPixelFormat = "ax::rhi::PixelFormat::ASTC6x6";
                        break;
                    case ax::rhi::PixelFormat::ASTC8x5:
                        sPixelFormat = "ax::rhi::PixelFormat::ASTC8x5";
                        break;
                    case ax::rhi::PixelFormat::ASTC8x6:
                        sPixelFormat = "ax::rhi::PixelFormat::ASTC8x6";
                        break;
                    case ax::rhi::PixelFormat::ASTC8x8:
                        sPixelFormat = "ax::rhi::PixelFormat::ASTC8x8";
                        break;
                    case ax::rhi::PixelFormat::ASTC10x5:
                        sPixelFormat = "ax::rhi::PixelFormat::ASTC10x5";
                        break;
                    case ax::rhi::PixelFormat::RGBA8:
                        sPixelFormat = "ax::rhi::PixelFormat::RGBA8";
                        break;
                    case ax::rhi::PixelFormat::BGRA8:
                        sPixelFormat = "ax::rhi::PixelFormat::BGRA8";
                        break;
                    case ax::rhi::PixelFormat::RGB8:
                        sPixelFormat = "ax::rhi::PixelFormat::RGB8";
                        break;
                    case ax::rhi::PixelFormat::RGB565:
                        sPixelFormat = "ax::rhi::PixelFormat::RGB565";
                        break;
                    case ax::rhi::PixelFormat::RGBA4:
                        sPixelFormat = "ax::rhi::PixelFormat::RGBA4";
                        break;
                    case ax::rhi::PixelFormat::RGB5A1:
                        sPixelFormat = "ax::rhi::PixelFormat::RGB5A1";
                        break;
                    case ax::rhi::PixelFormat::R8:
                        sPixelFormat = "ax::rhi::PixelFormat::R8";
                        break;
                    case ax::rhi::PixelFormat::RG8:
                        sPixelFormat = "ax::rhi::PixelFormat::RG8";
                        break;
                    case ax::rhi::PixelFormat::RGBA32F:
                        sPixelFormat = "ax::rhi::PixelFormat::RGBA32F";
                        break;
                    case ax::rhi::PixelFormat::D24S8:
                        sPixelFormat = "ax::rhi::PixelFormat::D24S8";
                        break;
                    case ax::rhi::PixelFormat::COUNT:
                        sPixelFormat = "ax::rhi::PixelFormat::COUNT";
                        break;
                    case ax::rhi::PixelFormat::NONE:
                        sPixelFormat = "ax::rhi::PixelFormat::NONE";
                        break;
                    default:
                        sPixelFormat = "ax::rhi::PixelFormat::UNKNOWN";
                        break;
                    }



                    auto bitsPerPixel = selectedTexture2DAsset->getBitsPerPixelForFormat();
                    std::string name = fs::path(selectedTexture2D->getPath()).filename().string();

                    ImGui::Text("%s\nSize: %d, %d\n%s\nBits per Pixel: %d", name.c_str(), textureWidth, textureHeight, sPixelFormat.c_str(),
                                bitsPerPixel);
                    ImGui::EndTooltip();
                }
                if (ret)
                {
                    selectedFileProperty = selectedFile;
                    //  selectedFile.clear();
                    //  selectedTexture2D = nullptr;
                    // selectedTexture2DAsset = nullptr;
                }

                ImGui::PopID();
            }
            else
            {
                ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "Error loading preview");
            }
        }
        break;
        }
        }
    }
    ImGui::End();
}

void AssetBrowser::PreviewFolder()
{
    if (ImGui::Begin("Folder Preview"))
    {
        std::string currentDirStr = currentDir.string();
        std::replace(currentDirStr.begin(), currentDirStr.end(), '\\', '/');
        ImGui::TextColored(ImVec4(0.2f, 0.6f, 1.0f, 1.0f), "Folder: %s", currentDirStr.c_str());
        ImGui::Separator();

        if (assetType != AssetType::image)
        {
            // Audio and fonts have no natural thumbnail, so show them as a simple selectable
            // list instead of the image grid below.
            ImU32 markerColor = assetType == AssetType::audio ? IM_COL32(100, 170, 255, 255)
                                                                : IM_COL32(255, 170, 80, 255);
            for (size_t i = 0; i < folderPreviewItems.size(); i++)
            {
                const auto& [path, texture] = folderPreviewItems[i];
                std::string name            = fs::path(path).filename().string();
                bool isSelected             = (selectedFile == path);

                ImGui::PushID(static_cast<int>(i));
                ImVec2 cursor = ImGui::GetCursorScreenPos();
                ImGui::GetWindowDrawList()->AddCircleFilled(
                    ImVec2(cursor.x + 6, cursor.y + ImGui::GetTextLineHeight() * 0.5f), 5.0f, markerColor);
                ImGui::Indent(18.0f);
                if (ImGui::Selectable(name.c_str(), isSelected))
                {
                    selectedFile           = path;
                    selectedTexture2D      = nullptr;
                    selectedTexture2DAsset = nullptr;
                    if (selectedAudioId != ax::AudioEngine::INVALID_AUDIO_ID)
                    {
                        ax::AudioEngine::stop(selectedAudioId);
                        selectedAudioId = ax::AudioEngine::INVALID_AUDIO_ID;
                    }
                }
                ImGui::Unindent(18.0f);
                ImGui::PopID();
            }
        }
        else
        {
            ImVec2 spaceAvailable = ImGui::GetContentRegionAvail();

            constexpr int itemSize    = 64.0f;
            constexpr int itemSpacing = 8.0f;
            float itemTotalWidth      = itemSize + itemSize;

            // Calculate the number of items per row
            int itemsPerRow = std::max(1, static_cast<int>(spaceAvailable.x / (itemTotalWidth + 0.5f)));
            //    spaceAvailable.x = itemsPerRow * itemTotalWidth;
            //      ImGui::SetNextWindowContentSize(spaceAvailable);
            {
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
                        // int w = std::max(static_cast<int>(width / delta), itemSize);
                        // int h = std::max(static_cast<int>(height / delta), itemSize);
                        // bool ret = ImGui::ImageButton("", texID, ImVec2(w, h));
                        bool ret = ImGui::ImageButton("", texID, ImVec2(width / delta * 2, height / delta * 2));
                        if (ret)
                        {
                            selectedFile           = path;
                            selectedTexture2D      = texture;
                            selectedTexture2DAsset = texture;
                        }
                        ImGui::PopID();

                        // Truncate label if too wide
                        std::string displayName = name;
                        if (ImGui::CalcTextSize(displayName.c_str()).x > itemSize)
                        {
                            displayName = displayName.substr(0, 8) + "..";
                        }
                        float textWidth = ImGui::CalcTextSize(displayName.c_str()).x;
                        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (itemSize - textWidth) * 0.5f);
                        ImGui::TextWrapped("%s", displayName.c_str());
                    }
                    ImGui::EndGroup();

                    if (ImGui::BeginItemTooltip())  // isHover included
                    {
                        ImGui::Text("%s", name.c_str());
                        ImGui::EndTooltip();
                    }

                    // Row wrapping logic
                    int ii = (i + 1) % itemsPerRow;
                    if (ii != 0 && (ii * itemTotalWidth) < spaceAvailable.x)
                    {
                        ImGui::SameLine();
                    }
                }
                ImGui::PopStyleVar();
            }
        }
    }
    ImGui::End();
}

void AssetBrowser::FileBrowser()
{
    if (ImGui::Begin("Directory Browser"))
    {
        if (ImGui::BeginTabBar("MyTabBar"))
        {

            if (ImGui::BeginTabItem("Images"))
            {
                assetType = AssetType::image;
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Audio"))
            {
                assetType = AssetType::audio;
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Fonts"))
            {
                assetType = AssetType::font;
                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }

        std::string currentDirStr = currentDir.string();
        std::replace(currentDirStr.begin(), currentDirStr.end(), '\\', '/');
        ImGui::Text("Current Directory: %s", currentDirStr.c_str());
        if (ImGui::Button("  ..  "))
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
                    break;
                    //               on_folder_change(dir.path());
                }
            }
        }
        catch (const fs::filesystem_error& e)
        {
            ImGui::TextColored(ImVec4(1, 0, 0, 1), "Error: %s", e.what());
        }
    }
    ImGui::End();
}

void AssetBrowser::Render()
{
    Dock();
    AssetViewer();
    FileBrowser();
    PreviewFolder();
}

void AssetBrowser::on_folder_change(const fs::path& path)
{
    static fs::path lastScannedDir;
    static AssetType lastScannedType = static_cast<AssetType>(-1);

    currentDir = path;

    // Avoid re-walking the directory (and re-decoding every image in it) on every single
    // ImGui frame; only rescan when the folder or the active asset-type tab actually changed.
    if (currentDir == lastScannedDir && assetType == lastScannedType)
        return;

    lastScannedDir  = currentDir;
    lastScannedType = assetType;

    folderPreviewItems.clear();

    try
    {
        for (const fs::directory_entry& entry : fs::directory_iterator(currentDir))
        {
            if (entry.is_directory())
                continue;

            auto a = entry.path().string();
            if (a.size() == 0)
                continue;

            const auto ext = entry.path().extension();
            ax::Texture2D* texture = nullptr;
            bool matches            = false;

            switch (assetType)
            {
            case AssetType::audio:
                matches = isSoundExtension(ext);
                break;
            case AssetType::font:
                matches = isFontExtension(ext);
                break;
            case AssetType::image:
            default:
                matches = isImageExtension(ext);
                if (matches)
                    texture = ax::Director::getInstance()->getTextureCache()->addImage(a);
                break;
            }

            if (matches)
                folderPreviewItems.emplace_back(a, texture);
        }
    }
    catch (const fs::filesystem_error&)
    {
        // Directory became inaccessible (removed, permission denied, etc). Leave the
        // preview list empty instead of letting the exception escape into the ImGui draw loop.
    }
}

// void AssetBrowser::on_file_select()
//{
//     if (selectedTexture2D)
//     {
//         ImTextureID texID = (ImTextureID)(intptr_t)selectedTexture2D;
//         ImGui::PushID(texID);
//         bool ret = ImGui::ImageButton(
//             "", texID,
//             ImVec2(selectedTexture2D->getContentSize().width / 2, selectedTexture2D->getContentSize().height / 2));
//         ImGui::PopID();
//     }
// }

void AssetBrowser::Close()
{
    //     ImGui::End();
}

std::string AssetBrowser::getSelectedFile()
{
    std::replace(selectedFileProperty.begin(), selectedFileProperty.end(), '\\', '/');
    return selectedFileProperty;
};

// void LiveEditor::ShowAssetsWindow()
//{
//     static bool isActiv = true;
//     Init();
//     Render();
//     return;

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
//}
