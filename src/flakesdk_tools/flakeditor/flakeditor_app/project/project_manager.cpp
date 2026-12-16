#include "project_manager.h"

#include <flake_engine/flake_engine.h>
#include <filesystem>

inline Flake::GlobalServer globalServer;
inline Flake::FileServer fileServer;
inline Flake::OutputServer ouputServer;

using namespace Flakeditor;

const std::string PROJECT_FILE_EXTENSION = ".flproj";

void EditorProjectManager::open_project(std::string path)
{
    std::error_code ec;
    const std::filesystem::path dir(path);

    if (!std::filesystem::is_directory(dir, ec)) {
        if (ec) {
            ouputServer.printErr("Couldn't check path: " + ec.message());
            globalServer.setVariable("EDITOR_ERR_POPUP_VALUE", std::string("Couldn't check path: " + ec.message()));
            globalServer.setVariable("EDITOR_SHOW_ERR_POPUP", true);
        } else {
            ouputServer.printErr("Path is not a directory " + path);
            globalServer.setVariable("EDITOR_ERR_POPUP_VALUE", std::string("Path is not a directory " + path));
            globalServer.setVariable("EDITOR_SHOW_ERR_POPUP", true);
        }
        return;
    } 
    
    for (const auto& file : std::filesystem::directory_iterator(path))
    {   
        if (file.is_regular_file() && file.path().extension() == (std::string)".flproj") {
            std::string projectPath = path;
            globalServer.setVariable("EDITOR_CURRENT_PROJECT_PATH", projectPath);
            ouputServer.println("Project path set! Path contains '.flproj'!");
            globalServer.setVariable("EDITOR_OPEN_PROJECT_FINISHED", true);

            return;
        }
    }
    ouputServer.printErr("Couldn't locate '.flproj' file inside the given path!");
    globalServer.setVariable("EDITOR_ERR_POPUP_VALUE", std::string("Couldn't locate '.flproj' file inside the given path!"));
    globalServer.setVariable("EDITOR_SHOW_ERR_POPUP", true);
}