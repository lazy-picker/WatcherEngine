#include "App/app.hpp"
#include <iostream>
#include <memory>

int main() {
  std::cout << "Initializing Vulkan Engine..." << std::endl;
  std::unique_ptr<App> back = std::make_unique<App>();
  back->Run();
  return 0;
}
