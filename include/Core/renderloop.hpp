#pragma once

#include "Core/device.hpp"
#include "Core/pipeline.hpp"
#include "Core/swapchain.hpp"
#include "Window/glfw_window.hpp"
#include "Window/window.hpp"
#include <vulkan/vulkan_raii.hpp>
class RenderLoop {
private:
  const Windows::GlfwWindow &glfw_window;
  const Device::LDevice &logicalDevice;
  Device::PhyDevice &physicalDevice;
  const Device::Queue &queue;
  Swapchain::Swapchain_ &swapChain;
  Pipeline::GraphicsPipeline &graphicsPipeline;
  Windows::ImguiWindow &ImguiWindow;

  vk::raii::CommandPool commandPool = nullptr;
  vk::raii::CommandBuffer commandBuffer = nullptr;
  vk::raii::Semaphore RederingImage = nullptr;
  vk::raii::Semaphore ImageReady = nullptr;
  vk::raii::Buffer buffer = nullptr;
  vk::raii::DeviceMemory bufferMemory = nullptr;

public:
  RenderLoop(const Windows::GlfwWindow &, const Device::LDevice &,
             Device::PhyDevice &, const Device::Queue &,
             Swapchain::Swapchain_ &, Pipeline::GraphicsPipeline &,
             Windows::ImguiWindow &);
  ~RenderLoop();

  void startRenderLoop();
};
