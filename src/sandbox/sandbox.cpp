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
    Datatypes::MeshObject cube2;
    Datatypes::MeshObject cube3;
    cube.mesh.makeCube();
    cube2.mesh.makeCube();
    cube3.mesh.makeCube();

    Datatypes::Material material;
    Datatypes::Material material2;
    material.texture.setTexture("src\\sandbox\\asssets\\catpfp.png", 1);
    material.texture.filer = Datatypes::ImageFilter::LINEAR;
    material.texture.repeat_mode = Datatypes::ImageRepeatMode::REPEAT;

    material2.texture.setTexture("src\\sandbox\\asssets\\femme_soule.png", 2);
    material2.texture.filer = Datatypes::ImageFilter::LINEAR;
    material2.texture.repeat_mode = Datatypes::ImageRepeatMode::REPEAT;

    cube.material = material;
    cube2.material = material2;
    cube3.material = material;

    Datatypes::Camera camera;
    camera.setFreeCamera(true);

    renderServer.addToQueue(cube);
    renderServer.addToQueue(cube2);
    renderServer.addToQueue(cube3);

    cube2.setPosition(1,1,1);
    cube3.setPosition(-1,-1,-1);

    float x = 1.0f; 
    float y = 1.0f;
    float z = 1.0f;
    bool triplanar = false;
    float uvsx = 1.0f;
    float uvsy = 1.0f;
    float uvox = 0.0f;
    float uvoy = 0.0f;

    while (!windowServer.shouldWindowClose(window))
    {   
        windowServer.updateWindow(window);

        camera.setResolution(window.width, window.height);

        camera.update();
        renderServer.setCameraProjection(camera.getProjection());
        renderServer.setCameraTransform(camera.getViewMatrix());

        cube.scale.x = x;
        cube.scale.y = y;
        cube.scale.z = z;
        cube.material.triplanar = triplanar;
        cube.material.uv_scale.x = uvsx;
        cube.material.uv_scale.y = uvsy;
        cube.material.uv_offset.x = uvox;
        cube.material.uv_offset.y = uvoy;
        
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
        ImGui::DragFloat("Scale X", &x, 0.25f);
        ImGui::DragFloat("Scale Y", &y, 0.25f);
        ImGui::DragFloat("Scale Z", &z, 0.25f);
        ImGui::Checkbox("Triplanar", &triplanar);
        ImGui::DragFloat("UVs X", &uvsx, 0.25f);
        ImGui::DragFloat("UVs Y", &uvsy, 0.25f);
        ImGui::DragFloat("UVo X", &uvox, 0.25f);
        ImGui::DragFloat("UVo Y", &uvoy, 0.25f);

        ImGui::End();

        uiServer.end();
    }

    uiServer.destroy();
    windowServer.closeWindow(window);

    return 0;
} 