#pragma once

#include "engine/Window/window.hpp"
#include <cstdint>
#include <vector>
#define VK_USE_PLATFORM_XLIB_KHR
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_raii.hpp>
#include <X11/Xlib.h>

namespace engine::core {
class VulkanBackend {
private:

    engine::window::PyWindow *dataObjects;


  vk::Viewport viewport;
  vk::Rect2D scissor;
  std::vector<vk::raii::Semaphore> imageAvailable;
  std::vector<vk::Fence> imageInFlight;
  std::vector<vk::raii::Semaphore> imageInRendering;
  std::vector<vk::raii::Fence> fences;
  uint32_t current_index=0;

  vk::raii::Context context;
  vk::raii::Instance instance = nullptr;
  vk::raii::SurfaceKHR surface = nullptr;
  vk::raii::PhysicalDevice physicalDevice = nullptr;
  vk::raii::Device device = nullptr;
  vk::SurfaceCapabilitiesKHR surface_cap;
  vk::raii::Queue graphicsQueue = nullptr;
  vk::raii::Queue presentQueue = nullptr;
  vk::raii::SwapchainKHR swapChain = nullptr;
  //vk::raii::Image mssaImage=nullptr;
  std::vector<vk::Image> images;
  std::vector<vk::raii::ImageView> imageViews;
  vk::raii::Pipeline graphicsPipeline = nullptr;
  vk::raii::CommandPool commandPool = nullptr;
  vk::raii::CommandBuffers commandBuffers = nullptr;
  std::vector<vk::CommandBuffer> commandBufferVK;

  uint32_t graphicsQueueFamilyIndex = 0;
  uint32_t presentQueueFamilyIndex = 0;

  void test();

  void createInstance();
  void createSurface(Display *dpy, Window window);
  void pickPhysicalDevice();
  void createLogicalDevice();
  vk::SurfaceFormatKHR getFormat();
  void createSwapChain();
  //void createMssaImages();
  void createImageView();
  void createGraphicsPipeline();
  void createCommandPool();
  void recordCommands(uint32_t);
  void createSyncObjects();

public:
  void mainLoop();
  VulkanBackend(engine::window::PyWindow *dataObjects);
  ~VulkanBackend();

  // Initialize Vulkan taking X11 display pointer and window ID
  void init(unsigned long displayPtr, unsigned long windowId);

  // Getters for swapchain and other usage
  vk::raii::PhysicalDevice &getPhysicalDevice() { return physicalDevice; }
  vk::raii::Device &getDevice() { return device; }
  vk::raii::SurfaceKHR &getSurface() { return surface; }
  uint32_t getGraphicsQueueFamily() const { return graphicsQueueFamilyIndex; }
  uint32_t getPresentQueueFamily() const { return presentQueueFamilyIndex; }
  void setSurfaceCapabilities();
  void info();
  void Run();

};
} // namespace engine::core
