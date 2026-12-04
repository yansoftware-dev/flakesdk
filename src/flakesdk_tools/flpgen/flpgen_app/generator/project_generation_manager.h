#pragma once 

#include <string>

namespace FlPGen
{
    class FlakeProjectGenerationManager
    {
    public:
        void generate_project(std::string name, std::string path);
    };
}