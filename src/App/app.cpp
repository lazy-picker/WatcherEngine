#include "App/app.hpp"
#include "Core/device.hpp"
#include "Core/instance.hpp"
#include "Core/pipeline.hpp"
#include "Core/renderloop.hpp"
#include "Core/swapchain.hpp"
#include "Window/window.hpp"
#include <GLFW/glfw3.h>
#include <iostream>
#include <memory>

App::App()
    : glfwWindow(std::make_unique<Windows::GlfwWindow>()),
      instance(std::make_unique<Instance>()),
      surface(std::make_unique<Device::Surface>(*instance.get(),
                                                *glfwWindow.get())),
      physicalDevice(
          std::make_unique<Device::PhyDevice>(*instance.get(), *surface.get())),
      logicalDevice(std::make_unique<Device::LDevice>(*physicalDevice.get())),
      queue(std::make_unique<Device::Queue>(*physicalDevice.get(),
                                            *logicalDevice.get())),
      swapchain(std::make_unique<Swapchain::Swapchain_>(
          *physicalDevice.get(), *surface.get(), *queue.get(),
          *logicalDevice.get(), *glfwWindow.get())),
      graphicsPipeline(std::make_unique<Pipeline::GraphicsPipeline>(
          *logicalDevice.get(), *physicalDevice.get())),
      imguiWindow(std::make_unique<Windows::ImguiWindow>(
          *glfwWindow.get(), *instance.get(), *physicalDevice.get(),
          *logicalDevice.get(), *queue.get())),
      renderLoop(std::make_unique<RenderLoop>(
          *glfwWindow.get(), *logicalDevice.get(), *physicalDevice.get(),
          *queue.get(), *swapchain.get(), *graphicsPipeline.get(),
          *imguiWindow.get())) {}

App::~App() {}

void App::Run() {
  std::cout << "Running the backend \n";
  imguiWindow->createIframe();
  renderLoop->startRenderLoop();
  while (!glfwWindow->isWindowClosed()) {
    glfwWindow->pollEvents();
  }
}
