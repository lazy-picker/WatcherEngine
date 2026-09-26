#include "engine/Shaders/shader.hpp"
#include <cstdint>
#include <fstream>
#include <ios>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

static std::string extractFilename(const std::string &path) {
  size_t pos = path.find_last_of("/\\");
  if (pos == std::string::npos)
    return path;
  return path.substr(pos + 1);
}

std::vector<uint32_t> Shader::ReadShader(std::string location) {
  std::string filename = extractFilename(location);
  std::vector<std::string> candidates = {
      location,
      "dist/" + filename,

  };

  std::ifstream file;
  std::string foundPath;
  for (const auto &path : candidates) {
    file.open(path, std::ios_base::binary | std::ios_base::ate);
    if (file.is_open()) {
      foundPath = path;
      break;
    }
    file.clear();
  }

  if (!file.is_open()) {
    throw std::runtime_error("Failed to open shader file: " + location);
  }

  size_t fsize = file.tellg();
  std::vector<uint32_t> buffer((fsize + sizeof(uint32_t) - 1) /
                               sizeof(uint32_t));
  file.seekg(0, std::ios::beg);
  file.read(reinterpret_cast<char *>(buffer.data()), fsize);
  file.close();

  return buffer;
}
