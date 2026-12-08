#include "project_generation_manager.h"

#include <flake_engine/flake_engine.h>
#include <filesystem>

#include "nix/nix_generator.h"
#include "cmake/cmake_generator.h"
#include "engine/engine_generator.h"

inline Flake::GlobalServer globalServer;
inline Flake::FileServer fileServer;
inline Flake::OutputServer outputServer;

using namespace FlPGen;

const std::string PROJECT_FILE_EXTENSION = std::string(".flproj");

void FlakeProjectGenerationManager::generate_project(std::string name, std::string path)
{
    //- Create BASE (Project folder, Project File, Resource File).
    outputServer.println(" * Generating folders");
    fileServer.createFolder(name, path);
    std::filesystem::path project_path = std::filesystem::path(path) / name;

    Flake::File project_file = fileServer.createFile(name + PROJECT_FILE_EXTENSION, project_path.string());
    fileServer.writeFile(project_file, std::string("FLAKE_SDK_PROJECT"));

    fileServer.createFolder("res", project_path.string());

    //- Generate NIX file.
    outputServer.println(" * Generating Nix Flake");
    FlakeNixGenerator nix_generator;
    nix_generator.generate_nix_file(project_path.string());

    //- Generate CMakeFiles.txt.
    outputServer.println(" * Generating CMakeLists.txt");
    FlakeCMakeGenerator cmake_generator;
    cmake_generator.generate_cmake_file(project_path.string(), name);

    //- Generate the engine source.
    FlakeEngineGenerator engine_generator;
    engine_generator.generate_engine(std::any_cast<std::string>(globalServer.getVariable("ENGINE_PATH")), project_path.string());

    //---
    outputServer.println(" * Generating is now done!");
}