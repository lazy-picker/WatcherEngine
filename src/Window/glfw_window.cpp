#include <GLFW/glfw3.h>
#include <iostream>

#include "Window/glfw_window.hpp"

namespace Windows {

GlfwWindow::GlfwWindow() {

  if (!glfwInit()) {
    std::cout << "window not created " << std::endl;
    exit(-1);
  }
  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  glfwWindowHint(GLFW_VISIBLE, GLFW_TRUE);
  this->window = glfwCreateWindow(width, height, title.c_str(), NULL, NULL);
  if (window == nullptr) {
    std::cout << "NULL WINDOW";
    exit(1);
  }

  glfwShowWindow(window);
  glfwFocusWindow(window);
}

GlfwWindow::~GlfwWindow() {
  glfwDestroyWindow(window);
  glfwTerminate();
}
void GlfwWindow::pollEvents() { glfwPollEvents(); }
} // namespace Windows
