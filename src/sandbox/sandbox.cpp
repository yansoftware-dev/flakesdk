#include <flake_engine/flake_engine.h>

#include <any>
#include <string>
#include <cstdlib>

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
    Datatypes::MeshObject cube2;
    cube.mesh.makeCube();
    cube2.mesh.makeCube();

    cube.setPosition(1.0f, 0.0f, 0.0f);
    cube2.setPosition(-1.0f, 0.0f, 0.0f);

    Datatypes::Material material;
    material.texture.setTexture("src\\sandbox\\asssets\\catpfp.png", 1);
    material.texture.filter = Datatypes::ImageFilter::NEAREST;
    material.texture.repeat_mode = Datatypes::ImageRepeatMode::REPEAT;
    Datatypes::Material material2;
    material.texture.setTexture("src\\sandbox\\asssets\\femme_soule.png", 2);
    material.texture.filter = Datatypes::ImageFilter::NEAREST;
    material.texture.repeat_mode = Datatypes::ImageRepeatMode::REPEAT;

    cube.material = material;
    cube2.material = material2;

    Datatypes::Camera camera;
    camera.setFreeCamera(true);

    renderServer.addToQueue(cube);
    renderServer.addToQueue(cube2);

    while (!windowServer.shouldWindowClose(window))
    {   
        windowServer.updateWindow(window);

        camera.setResolution(window.width, window.height);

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
        if (ImGui::Checkbox("Wireframe", &wireframe_enabled))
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