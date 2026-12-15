#pragma once

#if __has_include("ImGui/ImGuiPresenter.h")
#    define AX_ENABLE_EXT_IMGUI 1
#else
#    define AX_ENABLE_EXT_IMGUI 0
#endif

#if __has_include("DrawNodeEx/DrawNodeEx.h")
#    define AX_ENABLE_EXT_DRAWNODEEX 1
#else
#    define AX_ENABLE_EXT_DRAWNODEEX 0
#endif

#if __has_include("LiveEditor/LiveEditor.h")
#    define AX_ENABLE_EXT_LIVEEDITOR 1
#else
#    define AX_ENABLE_EXT_LIVEEDITOR 0
#endif
