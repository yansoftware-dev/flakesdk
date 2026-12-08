#include "flpgen_ui.h"

#include <flake_engine/flake_engine.h>

inline Flake::GlobalServer globalServer;
inline Flake::UIServer uiServer;

using namespace FlPGen;

char project_name[255];
char project_path[255];
char engine_path[255];

ImFont* title_font = nullptr;
ImFont* mono_font = nullptr;

void FlakeProjectGeneratorUI::initialize()
{
    uiServer.ui_init();
    uiServer.ui_set_style(Flake::UIStyle::DARK);

    ImGuiIO& io = ImGui::GetIO();
    title_font = io.Fonts->AddFontFromFileTTF("src/flakesdk_tools/flpgen/flpgen_app/fonts/CascadiaCodeNF.ttf", 17.0f, nullptr);
    mono_font = io.Fonts->AddFontFromFileTTF("src/flakesdk_tools/flpgen/flpgen_app/fonts/CascadiaMonoNF.ttf", 17.0f, nullptr);

    ImGui::PushFont(mono_font, 0.0f);
}

void FlakeProjectGeneratorUI::update()
{
    uiServer.ui_begin();

    ImGui::PushFont(title_font, 0.0f);
    ImGui::Begin("Generate a FlakeSDK Project:", nullptr, ImGuiWindowFlags_NoCollapse);
    ImGui::PopFont();

    ImGui::Spacing();

    ImGui::PushFont(mono_font, 0.0f);
    
    ImGui::TextUnformatted("Project name:");
    ImGui::SameLine();
    ImGui::InputText("##Project name", project_name, sizeof(project_name));

    ImGui::Spacing();

    ImGui::TextUnformatted("Project path:");
    ImGui::SameLine();
    ImGui::InputText("##Project path:", project_path, sizeof(project_path));

    ImGui::Spacing();

    ImGui::TextUnformatted("Engine path:");
    ImGui::SameLine();
    ImGui::InputText("##Engine path:", engine_path, sizeof(engine_path));
    ImGui::PopFont();

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    ImGui::TextWrapped("Flake Project Generator will generate a project with all the essential files.");
    ImGui::Spacing();
    ImGui::TextWrapped("The engine source code will be inluded inside of your project. Please do not modify the source code unless more customisation is desired.");
    ImGui::Spacing();
    ImGui::TextWrapped("A flake.nix file will be generated with all the needed dependencies (such as GCC / GLFW / Graphics-drivers / CMake / GNUMake etc...) if the Nix Package Manager is available.");
    ImGui::Spacing();
    ImGui::TextWrapped("When using the Flake Project Compiler, the engine source code gets recompiled as well, allowing for more low-level access.");

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    if (ImGui::Button("GENERATE!"))
    {   
        globalServer.setVariable("PROJECT_NAME", std::string(project_name));
        globalServer.setVariable("PROJECT_PATH", std::string(project_path));
        globalServer.setVariable("ENGINE_PATH", std::string(engine_path));

        globalServer.setVariable("PROJ_GEN_START", true);
        globalServer.setVariable("PROJ_GEN_FINISH", false);
    }

    ImGui::End();

    uiServer.ui_end();
}

void FlakeProjectGeneratorUI::destroy()
{
    uiServer.ui_destroy();
}
