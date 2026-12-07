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

    std::string file_content = 
        "{\n"
        "\tdescription = \"A FlakeSDK Nix Flake for development environments for developers.\";\n"
        "\tinputs = {\n"
        "\t\tnixpkgs.url = \"github:NixOS/nixpkgs/nixos-unstable\";\n"
        "\t\tflake-utils.url = \"github:numtide/flake-utils\";\n"
        "\t};\n"
        "\toutputs = { nixpkgs, flake-utils, ... }:\n"
        "\t\tflake-utils.lib.eachDefaultSystem (system:\n"
        "\t\t\tlet\n"
        "\t\t\t\tpkgs = nixpkgs.legacyPackages.${system};\n"
        "\t\t\tin\n"
        "\t\t\t{\n"
        "\t\t\t\tdevShells.default = pkgs.mkShell {\n"
        "\t\t\t\t\tpackages = with pkgs; [\n"
        "\t\t\t\t\t\tcmake\n"
        "\t\t\t\t\t\tgcc\n"
        "\t\t\t\t\t\tgnumake\n"
        "\t\t\t\t\t\tglfw3\n"
        "\t\t\t\t\t\tglfw\n"
        "\t\t\t\t\t\tlibGL\n"
        "\t\t\t\t\t\tpython3\n"
        "\t\t\t\t\t\tpkg-config\n"
        "\t\t\t\t\t\tglm\n"
        "\t\t\t\t\t\tmesa\n"
        "\t\t\t\t\t\tgit\n"
        "\t\t\t\t\t];\n"
        "\t\t\t\t\tshellHook = ''\n"
        "\t\t\t\t\t\texport LIBGL_DRIVERS_PATH=\"${pkgs.mesa}/lib/dri\"\n"
        "\t\t\t\t\t\texport __EGL_VENDOR_LIBRARY_FILENAMES=\"${pkgs.mesa}/share/glvnd/egl_vendor.d/50_mesa.json\"\n"
        "\t\t\t\t\t\texport LD_LIBRARY_PATH=\"${pkgs.lib.makeLibraryPath [pkgs.libGL pkgs.mesa ]}:$LD_LIBRARY_PATH\"\n"
        "\t\t\t\t\t'';\n"
        "\t\t\t\t};\n"
        "\t\t\t}\n"
        "\t);\n"
        "}";

    fileServer.appendToFile(nix_flake_file, file_content);
}