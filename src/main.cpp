#include "backend/backend.hpp"
#include <iostream>

int main() {
  std::cout << "Initializing Vulkan Engine..." << std::endl;
  Backend back;
  back.Run();
  return 0;
}
