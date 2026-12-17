#pragma once

#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"
#include "imgui/imgui_stdlib.h"

namespace Flake {
    enum UIStyle {
        DARK,
        LIGHT,
        CLASSIC
    };

    class UIServer {
    public:
        void initialize();
        void setStyle(UIStyle style);
        void begin();
        void end();
        void destroy();
    private:
        float m_mainScale = 1.0f;
        ImGuiIO* m_io = nullptr;
    };
}