#include "flpgen_app.h"

#include <flake_engine/flake_engine.h>
#include <any>

#include "ui/flpgen_ui.h"
#include "core/flpgen_window.h"
#include "generator/project_generation_manager.h"

inline Flake::GlobalServer globalServer;
inline Flake::OutputServer outputServer;

using namespace FlPGen;

int FlakeProjectGeneratorApplication::run()
{   
    FlakeProjectGeneratorWindow window;
    FlakeProjectGeneratorUI ui;
    FlakeProjectGenerationManager gen_manager;

    globalServer.setVariable("PROJ_GEN_START", false);
    globalServer.setVariable("PROJ_GEN_FINISH", false);

    globalServer.setVariable("PROJECT_NAME", std::string(""));
    globalServer.setVariable("PROJECT_PATH", std::string(""));
    globalServer.setVariable("ENGINE_PATH", std::string(""));

    window.create("Flake Project Generator", 600, 600, false);
    ui.initialize();

    while (!window.shouldClose())
    {
        window.update();

        if (std::any_cast<bool>(globalServer.getVariable("PROJ_GEN_START")) && std::any_cast<bool>(globalServer.getVariable("PROJ_GEN_FINISH")) != true)
        {   
            outputServer.println("Starting generation");
            outputServer.println("-------------------");

            gen_manager.generate_project(
                std::any_cast<std::string>(globalServer.getVariable("PROJECT_NAME")),
                std::any_cast<std::string>(globalServer.getVariable("PROJECT_PATH"))
            );

            outputServer.println("-------------------");
            outputServer.println("Project name: " + std::any_cast<std::string>(globalServer.getVariable("PROJECT_NAME")));
            outputServer.println("Project path: " + std::any_cast<std::string>(globalServer.getVariable("PROJECT_PATH")));

            globalServer.setVariable("PROJ_GEN_FINISH", true);
        }

        ui.update();
    }

    ui.destroy();
    window.close();

    return 0;
}