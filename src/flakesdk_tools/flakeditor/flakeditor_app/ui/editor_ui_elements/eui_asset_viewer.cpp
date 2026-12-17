#include "eui_asset_viewer.h"

#include <flake_engine/flake_engine.h>
#include <filesystem>
#include <imgui/imgui_stdlib.h>

inline Flake::GlobalServer globalServer;
inline Flake::FileServer fileServer;

using namespace Flakeditor;

void EUIAssetViewer::handleAssetViewer()
{   
    ImGui::Begin("Asset Viewer", nullptr, ImGuiWindowFlags_NoCollapse);

    std::string project_path = std::any_cast<std::string>(globalServer.getVariable("EDITOR_CURRENT_PROJECT_PATH"));
    
    if (project_path != "none")
    {
        for (const auto& file : std::filesystem::directory_iterator(project_path))
        {   
            if (! file.exists()) { break; }

            if (file.is_regular_file())
            {   
                std::string filename_string = file.path().filename().string();
                const char* filename = filename_string.c_str();

                ImGui::SameLine();
                ImGui::ImageButton(filename, nullptr, ImVec2(50,50));
                
            }

            if (file.is_directory())
            {
                std::string dirname_string = file.path().filename().string() + "/ ";
                const char* dirname = dirname_string.c_str();
                
                ImGui::SameLine();
                ImGui::ImageButton(dirname, nullptr, ImVec2(50,50));
            }
        }
    }

    ImGui::End();
}