/*
Flake Software Development Kit

Name: sandbox.cpp
Author: Jan Matějka
Date created: 28.12.2026
Purpose: Testing features of the flake_engine library. 

All rights reserved under the APACHE 2.0 LICENSE
*/

#include <flake_engine/flake_engine.h>

inline Flake::WindowSystem windowSystem;
inline Flake::OutputSystem outputSystem;
inline Flake::UserInterfaceSystem uiSystem;
inline Flake::GlobalSystem globalSystem;
inline Flake::InputSystem inputSystem;

int main(void)
{   
    outputSystem.println("Creating window!");
    Flake::Window programWindow;
    windowSystem.createWindow(programWindow);

    outputSystem.println("Initializing User Interface!");
    Flake::UserInterfaceStyle uiStyle = Flake::UserInterfaceStyle::DARK;
    uiSystem.initialize();
    uiSystem.setStyle(uiStyle);

    outputSystem.println("Running main loop!");

    while (!windowSystem.windowShouldClose(programWindow))
    {
        uiSystem.begin();

        ImGui::Begin("Sandbox feature test");

        ImGui::Text("Current feature test: Rendering");
        if (ImGui::Button("Quit")) { windowSystem.setWindowShouldClose(programWindow, true); }

        ImGui::End();

        uiSystem.end();

        windowSystem.updateWindow(programWindow);
    }

    outputSystem.println("Ending User Interface!");
    uiSystem.destroy();

    outputSystem.println("Closing window!");
    windowSystem.closeWindow(programWindow);

    outputSystem.println("Shutting down!");
    return 0;
}