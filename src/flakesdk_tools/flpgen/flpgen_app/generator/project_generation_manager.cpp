#include "project_generation_manager.h"

#include <flake_engine/flake_engine.h>
#include <filesystem>

#include "nix/nix_generator.h"

inline Flake::GlobalServer globalServer;
inline Flake::FileServer fileServer;
inline Flake::OutputServer outputServer;

using namespace FlPGen;

const std::string PROJECT_FILE_EXTENSION = std::string(".flproj");

void FlakeProjectGenerationManager::generate_project(std::string name, std::string path)
{
    //- Create BASE (Project folder, Project File)
    fileServer.createFolder(name, path);
    std::filesystem::path project_path = std::filesystem::path(path) / name;

    Flake::File project_file = fileServer.createFile(name + PROJECT_FILE_EXTENSION, project_path.string());
    fileServer.writeFile(project_file, std::string("FLAKE_SDK_PROJECT"));

    //- Generate NIX file
    FlakeNixGenerator nix_generator;
    nix_generator.generate_nix_file(project_path.string());
}