#include "Core/instance.hpp"
#include "vulkan/vulkan.hpp"
#include <GLFW/glfw3.h>
#include <cstdint>
#include <iostream>
#include <string>

Instance::Instance() {
  vk::ApplicationInfo appInfo("Watcher", VK_MAKE_VERSION(1, 0, 0),
                              "Watcher Engine", VK_MAKE_VERSION(1, 0, 0),
                              VK_API_VERSION_1_3);

  const char *layers[] = {"VK_LAYER_KHRONOS_validation"};

  uint32_t count;
  const char **ext_names = glfwGetRequiredInstanceExtensions(&count);
  // Need to define the Windowing system Extension

  std::string ex_name = std::string(*ext_names);
  std::cout << "Name :" << ex_name;
  const char *extensions[] = {
      "VK_KHR_wayland_surface",
      VK_KHR_SURFACE_EXTENSION_NAME,
      VK_EXT_DEBUG_UTILS_EXTENSION_NAME,
  };

  vk::InstanceCreateInfo createInfo({}, &appInfo, layers, extensions);

  this->instance_ = vk::raii::Instance(context, createInfo);
}

Instance::~Instance() {}
