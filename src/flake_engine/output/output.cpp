#include "output.h"

using namespace Flake;

void OutputSystem::print(std::string value) { std::cout << value.c_str(); m_log.push_back(value); }
void OutputSystem::println(std::string value) { std::cout << value.c_str() << std::endl; m_log.push_back(value + "\n"); }
void OutputSystem::printErr(std::string value) { std::cout << "Error: " << value.c_str() << std::endl; m_log.push_back("Error: " + value + "\n"); }
void OutputSystem::printWarn(std::string value) { std::cout << "Warning: " << value.c_str() << std::endl; m_log.push_back("Warning: " + value + "\n"); }