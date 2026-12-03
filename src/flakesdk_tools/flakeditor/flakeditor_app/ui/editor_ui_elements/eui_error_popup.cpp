#include "eui_error_popup.h"

#include <flake_engine/flake_engine.h>

inline Flake::GlobalServer globalServer;

using namespace Flakeditor;

void EUIErrorPopup::handleErrorPopup()
{   bool show = std::any_cast<bool>(globalServer.getVariable("EDITOR_SHOW_ERR_POPUP"));

    ImGui::Begin("Error", &show, ImGuiWindowFlags_NoDocking);
    std::string error = std::any_cast<std::string>(globalServer.getVariable("EDITOR_ERR_POPUP_VALUE"));
    ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), error.c_str());
    if (ImGui::Button("OK")) {
        globalServer.setVariable("EDITOR_ERR_POPUP_VALUE", std::string(""));
        globalServer.setVariable("EDITOR_SHOW_ERR_POPUP", false);
    }
    ImGui::End();
}