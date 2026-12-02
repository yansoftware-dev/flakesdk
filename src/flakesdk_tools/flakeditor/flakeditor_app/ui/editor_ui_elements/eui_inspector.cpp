#include "eui_inspector.h"

#include <flake_engine/flake_engine.h>

inline Flake::GlobalServer globalServer;

using namespace Flakeditor;

char message[256];
float position[3];
float rotation[3];
float scale[3];

void EUIInspector::handleInspector()
{
    ImGui::Begin("Inspector", nullptr, ImGuiWindowFlags_NoCollapse);
    //Name
    ImGui::TextUnformatted("Name");
    ImGui::SameLine();
    ImGui::InputText("##Name", message, sizeof(message));
    // --- ImGui::SameLine();
    // --- ImGui::Button(u8"↺");
    //Position
    ImGui::TextUnformatted("Position");
    ImGui::SameLine();
    ImGui::DragFloat3("##Position", position, 0.25f);
    // --- ImGui::SameLine();
    // --- ImGui::Button(u8"##↺");
    //Rotation
    ImGui::TextUnformatted("Rotation");
    ImGui::SameLine();
    ImGui::DragFloat3("##Rotation", rotation, 0.25f);
    // --- ImGui::SameLine();
    // --- ImGui::Button(u8"##↺");
    //Scale
    ImGui::TextUnformatted("Scale   ");
    ImGui::SameLine();
    ImGui::DragFloat3("##Scale   ", scale, 0.25f);
    // --- ImGui::SameLine();
    // --- ImGui::Button(u8"##↺");

    ImGui::End();
}