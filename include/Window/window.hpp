#pragma once

#include <GLFW/glfw3.h>
#include <cstdint>
#include <string>
class Window {
private:
  // custom destructor

  uint32_t width = 720;
  uint32_t height = 480;
  std::string title = "Watcher Engine";

  GLFWwindow *window;
  uint32_t win_id;

public:
  Window();
  ~Window();

  uint32_t raw_id() const noexcept { return win_id; }
  const GLFWwindow &raw_window() const noexcept { return *window; }
};
