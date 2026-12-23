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
    bool wireframe_enabled = false;

    uiServer.initialize();
    uiServer.setStyle(Flake::UIStyle::DARK);

    Datatypes::MeshObject cube;
    cube.mesh.makeCube();

    Datatypes::Material material;
    material.texture.setTexture("src\\sandbox\\asssets\\femme_soule.png", 1);
    material.texture.filer = Datatypes::ImageFilter::LINEAR;
    material.texture.repeat_mode = Datatypes::ImageRepeatMode::REPEAT;

    cube.material = material;
    
    std::cout << material.texture.path << std::endl;
    std::cout << material.texture.path.c_str() << std::endl;

    Datatypes::Camera camera;
    camera.setFreeCamera(true);

    renderServer.addToQueue(cube);

    while (!windowServer.shouldWindowClose(window))
    {   
        windowServer.updateWindow(window);

        camera.setResolution(window.width, window.height);
        //std::cout << window.width << " " << window.height << std::endl;
        camera.update();
        renderServer.setCameraProjection(camera.getProjection());
        renderServer.setCameraTransform(camera.getViewMatrix());
        
        renderServer.clear();
        renderServer.render();

        uiServer.begin();

        ImGui::Begin("Feature test:", nullptr, ImGuiWindowFlags_NoDocking);
        ImGui::Text("Texture Loading!");

        if (ImGui::Button("Quit"))
        {
            windowServer.setWindowShouldClose(window, true);
        }
        if (ImGui::Checkbox("Wirefram", &wireframe_enabled))
        {   
            if (wireframe_enabled) {
                renderServer.setRenderMode(Flake::RenderMode::WIREFRAME);
            } else {
                renderServer.setRenderMode(Flake::RenderMode::NORMAL);
            }
        }

        ImGui::End();

        uiServer.end();
    }

    uiServer.destroy();
    windowServer.closeWindow(window);

    return 0;
} 