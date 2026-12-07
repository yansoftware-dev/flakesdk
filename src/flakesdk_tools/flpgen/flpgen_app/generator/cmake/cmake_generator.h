#pragma once

#include <string>

namespace FlPGen
{
    class FlakeCMakeGenerator
    {
    public:
        void generate_cmake_file(std::string path, std::string name);
    };
}