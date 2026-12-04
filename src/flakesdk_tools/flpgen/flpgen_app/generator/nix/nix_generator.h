#pragma once 

#include <string>

namespace FlPGen
{
    class FlakeNixGenerator
    {
    public:
        void generate_nix_file(std::string path);
    };
}