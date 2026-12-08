#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
int main() {
  std::fstream vert_file("./build/vert.spv",
                         std::ios::in | std::ios::binary | std::ios::ate);
  if (!vert_file.is_open()) {
    std::cout << "File cant be opened" << std::filesystem::current_path()
              << vert_file.tellg();
  }

  uint32_t file_size = vert_file.tellg();
  if (file_size == -1) {
    std::cout << "Cannot open file " << std::endl;
    exit(-1);
  }

  std::vector<uint32_t> vert_buff(file_size);

  vert_file.seekg(0);
  if (vert_file.read(reinterpret_cast<char *>(vert_buff.data()), file_size)) {
    std::cout << "coundlt read file" << std::endl;
  }
  std::cout << "Size Vert" << size << std::endl;

  return 0;
}
