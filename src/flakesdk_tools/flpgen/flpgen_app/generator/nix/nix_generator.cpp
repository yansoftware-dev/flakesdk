#include "nix_generator.h"

#include <flake_engine/flake_engine.h>
#include <filesystem>

inline Flake::FileServer fileServer;
inline Flake::OutputServer outputServer;

using namespace FlPGen;

void FlakeNixGenerator::generate_nix_file(std::string path)
{
    Flake::File nix_flake_file = fileServer.createFile("flake.nix", path);
    fileServer.writeFile(nix_flake_file, std::string(""));

    std::string flake_content = 
        "{\n"
        "   description = \"A FlakeSDK Nix Flake for development environments for developers.\";\n"
        "   inputs = {\n"
        "       nixpkgs.url = \"github:NixOS/nixpkgs/nixos-unstable\";\n"
        "       flake-utils.url = \"github:numtide/flake-utils\";\n"
        "   };\n"
        "   outputs = { nixpkgs, flake-utils, ... }:\n"
        "       flake-utils.lib.eachDefaultSystem (system:\n"
        "           let\n"
        "               pkgs = nixpkgs.legacyPackages.${system};\n"
        "           in\n"
        "           {\n"
        "               devShells.default = pkgs.mkShell {\n"
        "                   packages = with pkgs; [\n"
        "                       cmake\n"
        "                       gcc\n"
        "                       gnumake\n"
        "                       glfw3\n"
        "                       glfw\n"
        "                       libGL\n"
        "                       python3\n"
        "                       pkg-config\n"
        "                       glm\n"
        "                       mesa\n"
        "                       git\n"
        "                   ];\n"
        "                   shellHook = ''\n"
        "                       export LIBGL_DRIVERS_PATH=\"${pkgs.mesa}/lib/dri\"\n"
        "                       export __EGL_VENDOR_LIBRARY_FILENAMES=\"${pkgs.mesa}/share/glvnd/egl_vendor.d/50_mesa.json\"\n"
        "                       export LD_LIBRARY_PATH=\"${pkgs.lib.makeLibraryPath [pkgs.libGL pkgs.mesa ]}:$LD_LIBRARY_PATH\"\n"
        "                   '';\n"
        "               };\n"
        "           }\n"
        "       );\n"
        "}";

    fileServer.appendToFile(nix_flake_file, flake_content);
}