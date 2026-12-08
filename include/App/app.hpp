#pragma once

#include "Core/device.hpp"
#include "Core/instance.hpp"
#include "Core/pipeline.hpp"
#include "Core/renderloop.hpp"
#include "Core/swapchain.hpp"
#include "Window/window.hpp"
#include <memory>
class App {
private:
  std::unique_ptr<Windows::GlfwWindow> glfwWindow;
  std::unique_ptr<Instance> instance;
  std::unique_ptr<Device::Surface> surface;
  std::unique_ptr<Device::PhyDevice> physicalDevice;
  std::unique_ptr<Device::LDevice> logicalDevice;
  std::unique_ptr<Device::Queue> queue;
  std::unique_ptr<Swapchain::Swapchain_> swapchain;
  std::unique_ptr<Pipeline::GraphicsPipeline> graphicsPipeline;
  std::unique_ptr<Windows::ImguiWindow> imguiWindow;
  std::unique_ptr<RenderLoop> renderLoop;

public:
  App();
  ~App();
  void Run();
};
