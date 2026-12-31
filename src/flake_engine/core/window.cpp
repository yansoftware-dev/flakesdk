/*
Flake Software Development Kit

Name: window.h
Author: Jan Matějka
Date created: 28.12.2026
Purpose: Handle Window Classes and Window Systems

All rights reserved under the APACHE 2.0 LICENSE
*/

#include "window.h"

#include <stdexcept>

using namespace Flake;

Window::~Window()
{
    
}

WindowSystem::~WindowSystem()
{
    glfwTerminate();
}

void WindowSystem::framebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    auto* owner = static_cast<WindowSystem*>(glfwGetWindowUserPointer(window));
    if (owner != nullptr) {
        owner->m_framebuffer_width = width;
        owner->m_framebuffer_height = height;
    }
    glViewport(0, 0, width, height);
}

void WindowSystem::createWindow(Window& window)
{
    if (!glfwInit()) {
        throw std::runtime_error("Failed to initialize GLFW!");
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_CORE_PROFILE, GLFW_TRUE);

    if (window.state == WindowState::MAXIMIZED) { glfwWindowHint(GLFW_MAXIMIZED, GLFW_TRUE); }
    else if (window.state == WindowState::WINDOWED) { glfwWindowHint(GLFW_MAXIMIZED, GLFW_FALSE); }

    window.glfw_window = glfwCreateWindow(window.width, window.height, window.title.c_str(), nullptr, nullptr);
    if (!window.glfw_window) {
        glfwTerminate();
        throw std::runtime_error("Failed to create a GLFW window!");
    }

    glfwMakeContextCurrent(window.glfw_window);
    glfwSetWindowUserPointer(window.glfw_window, this);
    glfwSetFramebufferSizeCallback(window.glfw_window, framebufferSizeCallback);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        glfwDestroyWindow(window.glfw_window);
        window.glfw_window = nullptr;
        glfwTerminate();
        throw std::runtime_error("Failed to initialize GLAD!");
    }

    glfwGetFramebufferSize(window.glfw_window, &m_framebuffer_width, &m_framebuffer_height);
    glViewport(0, 0, m_framebuffer_width, m_framebuffer_height);
}

void WindowSystem::updateWindow(Window& window)
{
    glfwPollEvents();
    glfwSwapBuffers(window.glfw_window);
    framebufferSizeCallback(window.glfw_window, m_framebuffer_width, m_framebuffer_height);
    window.width = m_framebuffer_width;
    window.height = m_framebuffer_height;
    glViewport(0, 0, m_framebuffer_width, m_framebuffer_height);
    glClear(GL_COLOR_BUFFER_BIT);
}

void WindowSystem::closeWindow(Window& window)
{
    glfwDestroyWindow(window.glfw_window);
}

void WindowSystem::setWindowShouldClose(Window& window, bool yes_no)
{
    glfwSetWindowShouldClose(window.glfw_window, yes_no);
}

void WindowSystem::setWindowTitle(Window& window, std::string new_title)
{
    glfwSetWindowTitle(window.glfw_window, new_title.c_str());
}

bool WindowSystem::windowShouldClose(Window& window) const 
{
    return glfwWindowShouldClose(window.glfw_window);
}