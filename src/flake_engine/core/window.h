/*
Flake Software Development Kit

Name: window.h
Author: Jan Matějka
Date created: 28.12.2026
Purpose: Define Window Classes and Window Systems

All rights reserved under the APACHE 2.0 LICENSE
*/

#pragma once

#include <cstdint>
#include <string>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

namespace Flake
{   
    enum WindowState
    {
        WINDOWED,
        MAXIMIZED
    };

    class Window
    {
    public:   
        //Default values
        uint32_t width = 1280; 
        uint32_t height = 720; 
        std::string title = "Flake window";
        bool should_close = false;
        WindowState state = WindowState::WINDOWED; 
        GLFWwindow* glfw_window = nullptr;
        ~Window();
    };

    class WindowSystem
    {
    public:
        ~WindowSystem();

        void createWindow(Window& window);
        void updateWindow(Window& window);
        void closeWindow(Window& window);

        void setWindowShouldClose(Window& window, bool yes_no);
        void setWindowTitle(Window& window, std::string new_title);
        bool windowShouldClose(Window& window) const;
    private:
        static void framebufferSizeCallback(GLFWwindow* window, int width, int height);
        int m_framebuffer_width, m_framebuffer_height;        
    };
} // namespace Flake
