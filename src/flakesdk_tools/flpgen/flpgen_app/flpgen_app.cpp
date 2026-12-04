#include "flpgen_app.h"

#include <flake_engine/flake_engine.h>

#include "ui/flpgen_ui.h"
#include "core/flpgen_window.h"
#include "generator/project_generation_manager.h"

inline Flake::GlobalServer globalServer;

using namespace FlPGen;

int FlakeProjectGeneratorApplication::run()
{   
    FlakeProjectGeneratorWindow window;
    FlakeProjectGeneratorUI ui;
    FlakeProjectGenerationManager gen_manager;

    globalServer.setVariable("PROJ_GEN_START", true);
    globalServer.setVariable("PROJ_GEN_FINISH", false);

    window.create("Flake Project Generator", 600, 600, false);
    ui.initialize();

    gen_manager.generate_project("project", "folder");

    while (!window.shouldClose())
    {
        window.update();
        ui.update();
    }

    ui.destroy();
    window.close();

    return 0;
}