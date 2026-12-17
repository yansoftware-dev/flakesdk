#include <flake_engine/flake_engine.h>

#include <any>
#include <string>

inline Flake::GlobalServer globalServer;
inline Flake::RenderServer renderServer;
inline Flake::WindowServer windowServer;
inline Flake::FileServer fileServer;
inline Flake::InputServer inputServer;
inline Flake::UIServer uiServer;

int main(void)
{
    Flake::WindowObject window; 
    {
        window.height = 720;
        window.width = 720;
        window.title = "Sandbox";
        window.state = Flake::WindowState::windowed;
    }
    windowServer.createWindow(window);

    renderServer.initialize();
    renderServer.setRenderMode(Flake::RenderMode::NORMAL);

    uiServer.initialize();
    uiServer.setStyle(Flake::UIStyle::DARK);

    while (!windowServer.shouldWindowClose(window))
    {
        renderServer.render();

        uiServer.begin();
        // UI
        uiServer.end();
    }

    uiServer.destroy();
    windowServer.closeWindow(window);

    return 0;
} 