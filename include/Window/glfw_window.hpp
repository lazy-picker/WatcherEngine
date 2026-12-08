#pragma once
#include <GLFW/glfw3.h>
#include <cstdint>
#include <string>

namespace Windows {
class GlfwWindow {
private:
  uint32_t width = 720;
  uint32_t height = 480;
  std::string title = "Watcher Engine";

  uint32_t win_id;
  GLFWwindow *window;

public:
  GlfwWindow();
  ~GlfwWindow();
  GLFWwindow *raw() const noexcept { return window; }
  const uint32_t getWinId();

  bool isWindowClosed() { return glfwWindowShouldClose(window); }
  void pollEvents();
};

} // namespace Windows
