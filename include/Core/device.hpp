#pragma once

#include "Core/instance.hpp"
#include "Window/glfw_window.hpp"
#include "vulkan/vulkan.hpp"
#include <cstdint>
#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#include <vulkan/vulkan_raii.hpp>

namespace Device {

class Surface {
private:
  vk::raii::SurfaceKHR surface = nullptr;

public:
  Surface(const Instance &, const Windows::GlfwWindow &);
  ~Surface();
  const vk::raii::SurfaceKHR &raw() const noexcept { return surface; };
};

// Handles physical devices
class PhyDevice {
private:
  vk::raii::PhysicalDevice physical_device_ = nullptr;
  const Surface &surface;
  uint32_t graphicsQueueFamilyIndex = 0;
  vk::SurfaceCapabilitiesKHR surfaceCapabilities;

public:
  PhyDevice(const Instance &, const Surface &);
  ~PhyDevice();

  vk::SurfaceFormatKHR getSurfaceFormat() const noexcept;

  const vk::SurfaceCapabilitiesKHR &getCapabilities() const noexcept {
    return surfaceCapabilities;
  }

  const vk::raii::PhysicalDevice &raw() const noexcept {
    return physical_device_;
  }

  const uint32_t getGraphicsQueueFIndex() const noexcept {
    return graphicsQueueFamilyIndex;
  }

  void getDeviceInfo();
  void getExentions();
  vk::Format getImageFormat();
  uint32_t getMemoryType(uint32_t);
};

class LDevice {

private:
  vk::raii::Device device = nullptr;

public:
  const vk::raii::Device &raw() const noexcept { return device; };
  LDevice(const PhyDevice &);
  ~LDevice();
};

// Handles Queues
class Queue {
private:
  uint32_t graphicsQueueFamilyIndex = 0;
  uint32_t presentQueueFamilyIndex = 0;

  vk::raii::Queue graphicsQueue = nullptr;
  vk::raii::Queue presentQueue = nullptr;

public:
  Queue(const PhyDevice &, const LDevice &);
  ~Queue();

  const uint32_t getGraphicsQueueFIndex() const noexcept {
    return graphicsQueueFamilyIndex;
  };

  const vk::raii::Queue &raw() const noexcept { return graphicsQueue; };

  vk::DeviceQueueCreateInfo getCreateQueueInfo();
};

}; // namespace Device
