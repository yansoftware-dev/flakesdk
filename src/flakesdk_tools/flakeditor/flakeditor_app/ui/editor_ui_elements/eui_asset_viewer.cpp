#include "eui_asset_viewer.h"

#include <flake_engine/flake_engine.h>
#include <filesystem>

inline Flake::GlobalServer globalServer;
inline Flake::FileServer fileServer;

using namespace Flakeditor;

void EUIAssetViewer::handleAssetViewer()
{
    ImGui::Begin("AssetViewer", nullptr, ImGuiWindowFlags_NoCollapse);

    

    ImGui::End();
}