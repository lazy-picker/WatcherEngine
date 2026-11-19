#pragma once

#include "Core/instance.hpp"
#include <cstdint>
#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#include <vulkan/vulkan_raii.hpp>

namespace Device {

// Handles physical devices
class PhyDevice {
private:
  vk::raii::PhysicalDevice physical_device_ = nullptr;
  uint32_t graphicsQueueFamilyIndex = 0;

public:
  PhyDevice(const Instance &);
  ~PhyDevice();

  const vk::raii::PhysicalDevice &raw() const noexcept {
    return physical_device_;
  }

  const uint32_t getGraphicsQueueFIndex() const noexcept {
    return graphicsQueueFamilyIndex;
  }

  void getDeviceInfo();
  void getExentions();
};

class LDevice {
public:
  const vk::raii::Device &raw() const noexcept { return device; };
  LDevice(const PhyDevice &);
  ~LDevice();

private:
  vk::raii::Device device = nullptr;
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

  uint32_t getGraphicsQueueFIndex() { return graphicsQueueFamilyIndex; };

  vk::DeviceQueueCreateInfo getCreateQueueInfo();
};

}; // namespace Device
