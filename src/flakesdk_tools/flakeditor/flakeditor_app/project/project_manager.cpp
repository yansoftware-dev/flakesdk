#include "project_manager.h"

#include <flake_engine/flake_engine.h>
#include <filesystem>

inline Flake::GlobalServer globalServer;
inline Flake::FileServer fileServer;
inline Flake::OutputServer ouputServer;

using namespace Flakeditor;

const std::string PROJECT_FILE_EXTENSION = ".flproj";

//  void ProjectManager::new_project(std::string name, std::string path)
//  {   
//      fileServer.createFolder(name, path);
//      std::filesystem::path project_path = std::filesystem::path(path) / name;
//  
//      Flake::File project_file = fileServer.createFile(name + PROJECT_FILE_EXTENSION, project_path.string());
//      fileServer.writeFile(project_file, std::string("FLAKE_SDK project"));
//  
//      globalServer.setVariable("EDITOR_CURRENT_PROJECT_PATH", project_path.string());
//  }

void ProjectManager::open_project(std::string path)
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
        if (file.is_regular_file() && file.path().extension() == ".flproj") {
            std::string projectPath = path;
            globalServer.setVariable("EDITOR_CURRENT_PROJECT", projectPath);
            ouputServer.println("Project path set! Path contains '.flproj'!");
            return;
        }
        ouputServer.printErr("Couldn't locate '.flproj' file inside the given path!");
        globalServer.setVariable("EDITOR_ERR_POPUP_VALUE", std::string("Couldn't locate '.flproj' file inside the given path!"));
        globalServer.setVariable("EDITOR_SHOW_ERR_POPUP", true);
    }
}