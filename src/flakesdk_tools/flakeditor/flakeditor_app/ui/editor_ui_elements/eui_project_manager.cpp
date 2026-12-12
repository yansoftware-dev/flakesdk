#include "eui_project_manager.h"

#include <flake_engine/flake_engine.h>

inline Flake::GlobalServer globalServer;

using namespace Flakeditor;

void EUIProjectManager::handleProjectManager()
{   
    show = std::any_cast<bool>(globalServer.getVariable("EDITOR_SHOW_PROJECT_MANAGER"));

    ImGui::Begin("Open Project", &show, ImGuiWindowFlags_NoDocking);

    ImGui::Spacing();
    ImGui::TextUnformatted("Project Path:");
    ImGui::SameLine();
    ImGui::InputText("##Project Path:", project_path, sizeof(project_path));

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    ImGui::TextWrapped("If you dont have an existing project, please generate one using the Flake Project Generator");

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    if (ImGui::Button("Open"))
    {
        globalServer.setVariable("EDITOR_PROJECT_OPEN_START", true);
        globalServer.setVariable("EDITOR_WISH_PROJECT_PATH", std::string(project_path));
        show = false;
    }

    ImGui::End();

    globalServer.setVariable("EDITOR_SHOW_PROJECT_MANAGER", show);
}