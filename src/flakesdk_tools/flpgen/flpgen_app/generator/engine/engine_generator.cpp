#include "engine_generator.h"

#include <flake_engine/flake_engine.h>
#include <filesystem>

inline Flake::FileServer fileServer;
inline Flake::OutputServer outputServer;

using namespace FlPGen;

void FlakeEngineGenerator::generate_engine(std::string engine_path, std::string final_path)
{
    fileServer.copy(engine_path, final_path + std::string("/flake_engine"), Flake::CopyMethods::RECURSIVE);
}