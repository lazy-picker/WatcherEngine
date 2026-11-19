#include "Window/window.hpp"
#include <GLFW/glfw3.h>
#include <iostream>
Window::Window()
    : window(glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr)) {

  int in_ = glfwInit();
  if (in_ != GLFW_TRUE) {
    std::cout << "Failed to initialize the window" << std::endl;
  }
}

Window::~Window() { glfwTerminate(); }
