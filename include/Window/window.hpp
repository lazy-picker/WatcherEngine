#pragma once
#define IMGUI_DEFINE_MATH_OPERATORS

#include "Core/device.hpp"
#include "imgui.h"
#include <GLFW/glfw3.h>
#include <vulkan/vulkan_raii.hpp>
namespace Windows {

class ImguiWindow {
private:
  // custom destructor
  const vk::Device &logicalDevice;
  vk::raii::DescriptorPool descriptor_pool = nullptr;
  ImDrawData *drawData;

public:
  ImguiWindow(const Windows::GlfwWindow &window, const Instance &,
              const Device::PhyDevice &, const Device::LDevice &,
              const Device::Queue &);
  ~ImguiWindow();

  // uint32_t raw_id() const noexcept { return win_id; }
  // const GLFWwindow &raw_window() const noexcept { return *window; }

  void createIframe();

  ImDrawData *getDrawdata() { return drawData; };
};
} // namespace Windows
