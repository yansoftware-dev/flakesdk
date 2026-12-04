#include "flpgen_window.h"

#include <flake_engine/flake_engine.h>

inline Flake::WindowServer windowServer;

using namespace FlPGen;

void FlakeProjectGeneratorWindow::create(std::string name, uint32_t width, uint32_t height, bool maximized)
{   

    Flake::WindowState state;
    if (maximized){state = Flake::WindowState::maximized;}
    else { state = Flake::WindowState::windowed;}

    {
        window.title = name;
        window.width = width;
        window.height = height;
        window.state = state;    
    }

    windowServer.createWindow(window);
}

void FlakeProjectGeneratorWindow::update()
{
    windowServer.updateWindow(window);
}

void FlakeProjectGeneratorWindow::close()
{
    windowServer.closeWindow(window);
}

void FlakeProjectGeneratorWindow::setTitle(std::string& title)
{
    windowServer.changeWindowTitle(title, window);
}

bool FlakeProjectGeneratorWindow::shouldClose()
{
    return windowServer.shouldWindowClose(window);
}

void FlakeProjectGeneratorWindow::setShouldClose(bool value)
{
    windowServer.setWindowShouldClose(window, value);
}