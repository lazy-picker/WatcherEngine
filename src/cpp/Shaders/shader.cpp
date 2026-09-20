#include "engine/Shaders/shader.hpp"
#include <cstdint>
#include <fstream>
#include <ios>
#include <string>
#include <vector>
#include <stdexcept>

std::vector<uint32_t> Shader::ReadShader(std::string location) {
  std::ifstream file(location, std::ios_base::binary | std::ios_base::ate);
  if (!file.is_open()) {
    throw std::runtime_error("Failed to open shader file: " + location);
  }
  size_t fsize = file.tellg();
  std::vector<uint32_t> buffer(fsize / sizeof(uint32_t));
  file.seekg(0, std::ios::beg);
  file.read(reinterpret_cast<char *>(buffer.data()), fsize);
  file.close();
  return buffer;
}
