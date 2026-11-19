#include "Core/device.hpp"
#include "vulkan/vulkan.hpp"

#include <GLFW/glfw3.h>
#include <cstdint>
#include <iostream>
#include <vector>
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_raii.hpp>
namespace Device {
PhyDevice::PhyDevice(const Instance &instance) {

  std::vector<vk::raii::PhysicalDevice> devices_ =
      instance.raw().enumeratePhysicalDevices();

  int best = 0, index = 0;
  for (int i = 0; i < devices_.size(); i++) {
    vk::PhysicalDeviceProperties properties_ = devices_[i].getProperties();
    std::cout << "Device id: " << properties_.deviceID << std::endl;
    std::cout << "Device name :" << properties_.deviceName << std::endl;

    int priority;
    switch (properties_.deviceType) {
    case vk::PhysicalDeviceType::eDiscreteGpu:
      priority = 3;
      break;
    case vk::PhysicalDeviceType::eIntegratedGpu:
      priority = 2;
      break;
    default:
      priority = 0;
      break;
    }
    if (priority > best) {
      best = priority;
      index = i;
    }

    std::vector<vk::QueueFamilyProperties2> queue_family_ =
        devices_[i].getQueueFamilyProperties2();

    for (int i = 0; i < queue_family_.size(); i++) {
      std::cout << "Queue Family index :" << i << std::endl;
      bool hasGraphics =
          bool(queue_family_[i].queueFamilyProperties.queueFlags &
               vk::QueueFlagBits::eGraphics);
      bool hasCompute = bool(queue_family_[i].queueFamilyProperties.queueFlags &
                             vk::QueueFlagBits::eCompute);
      bool hasTransfer =
          bool(queue_family_[i].queueFamilyProperties.queueFlags &
               vk::QueueFlagBits::eTransfer);

      if (hasTransfer && hasCompute && hasGraphics) {
        graphicsQueueFamilyIndex = i;
      }
    }
    //     std::cout << "\n";
  }
  this->physical_device_ = devices_[index];
}
PhyDevice::~PhyDevice() {}

} // namespace Device
namespace Device {
LDevice::LDevice(const PhyDevice &physical_device_) {
  const float priority = 1.0f;
  uint32_t count = 0;

  const char **ptr__ = glfwGetRequiredInstanceExtensions(&count);
  std::vector<std::string> required_extensions(ptr__, ptr__ + count);
  std::vector<const char *> ext_name = {
      VK_KHR_SWAPCHAIN_EXTENSION_NAME, VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME,
      VK_EXT_VERTEX_INPUT_DYNAMIC_STATE_EXTENSION_NAME};
  for (int i = 0; i < count; i++) {
    required_extensions[i].append(required_extensions[i]);
  }

  vk::DeviceQueueCreateInfo queue_create_info_;
  queue_create_info_.setQueueCount(1);
  queue_create_info_.setQueueFamilyIndex(
      physical_device_.getGraphicsQueueFIndex());
  queue_create_info_.setQueuePriorities(priority);

  vk::StructureChain<vk::PhysicalDeviceFeatures2,
                     vk::PhysicalDeviceVulkan11Features,
                     vk::PhysicalDeviceVulkan13Features,
                     vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT,
                     vk::PhysicalDeviceMaintenance10FeaturesKHR>
      featureChain;

  vk::PhysicalDeviceVulkan11Features &pd_features11 =
      featureChain.get<vk::PhysicalDeviceVulkan11Features>();
  pd_features11.setShaderDrawParameters(true);
  vk::PhysicalDeviceVulkan13Features &pd_features13 =
      featureChain.get<vk::PhysicalDeviceVulkan13Features>();
  pd_features13.setDynamicRendering(true);
  pd_features13.setSynchronization2(true);
  vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT &pd_ext =
      featureChain.get<vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>();
  pd_ext.setExtendedDynamicState(true);

  vk::DeviceCreateInfo device_info_;
  device_info_.setQueueCreateInfoCount(1);
  device_info_.setPQueueCreateInfos(&queue_create_info_);
  device_info_.setEnabledExtensionCount(sizeof(ext_name));
  device_info_.setPEnabledExtensionNames(ext_name);
  device_info_.setPNext(featureChain.get());

  device = vk::raii::Device(physical_device_.raw(), device_info_);
}

LDevice::~LDevice() {}

}; // namespace Device

namespace Device {
Queue::Queue(const PhyDevice &physical_device_, const LDevice &logical_device) {
  this->graphicsQueueFamilyIndex = physical_device_.getGraphicsQueueFIndex();

  graphicsQueue =
      vk::raii::Queue(logical_device.raw(), graphicsQueueFamilyIndex, 0);

  std::cout << this->graphicsQueueFamilyIndex;
}
Queue::~Queue() {}

} // namespace Device
