#include "engine/Models/models.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
void Models::readGltf() {
  std::vector<std::filesystem::path> files;
  std::vector<std::filesystem::path> dirs;

  for (const auto &file :
       std::filesystem::recursive_directory_iterator("./dist/assets/")) {

    if (file.is_directory()) {
      std::cout << std::endl;
      std::cout << "Dir  --->" << file.path() << std::endl;
    } else {
      std::cout << "File --->" << file.path() << std::endl;
    }
  }
  std::fstream fst;
}
