#include "Core/device.hpp"
#include "Core/instance.hpp"
#include "vulkan/vulkan.hpp"

#include <GLFW/glfw3.h>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <sys/types.h>
#include <vector>
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_raii.hpp>

namespace Device {
Surface::Surface(const Instance &instance,
                 const Windows::GlfwWindow &glfwWindow) {
  VkSurfaceKHR surface_ = VK_NULL_HANDLE;
  auto res = glfwCreateWindowSurface(static_cast<VkInstance>(*instance.raw()),
                                     glfwWindow.raw(), nullptr, &surface_);
  if (res != VK_SUCCESS) {
    const char *errDesc = nullptr;
    int glfwErr = glfwGetError(&errDesc);
    std::cerr << "Res Failed! VkResult: " << res << " | GLFW Error (" << glfwErr
              << "): " << (errDesc ? errDesc : "None") << std::endl;
    std::exit(1);
  }

  this->surface = vk::raii::SurfaceKHR(instance.raw(), surface_);
}

Surface::~Surface() {}

} // namespace Device

namespace Device {
PhyDevice::PhyDevice(const Instance &instance, const Surface &surface_)
    : surface(surface_) {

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
  this->surfaceCapabilities =
      physical_device_.getSurfaceCapabilitiesKHR(surface.raw());
}
PhyDevice::~PhyDevice() {}

vk::SurfaceFormatKHR PhyDevice::getSurfaceFormat() const noexcept {
  std::vector<vk::SurfaceFormatKHR> formats =
      physical_device_.getSurfaceFormatsKHR(surface.raw());
  for (const auto &f : formats) {
    if (f.format == vk::Format::eB8G8R8A8Unorm &&
        f.colorSpace == vk::ColorSpaceKHR::eSrgbNonlinear) {
      return f;
    }
  }
  for (const auto &f : formats) {
    if (f.format == vk::Format::eR8G8B8A8Unorm) {
      return f;
    }
  }
  return formats.front();
}

vk::Format PhyDevice::getImageFormat() {
  return getSurfaceFormat().format;
}

uint32_t PhyDevice::getMemoryType(uint32_t typeBits) {
  vk::MemoryPropertyFlags requiredProperties =
      vk::MemoryPropertyFlagBits::eHostVisible |
      vk::MemoryPropertyFlagBits::eHostCoherent;
  vk::PhysicalDeviceMemoryProperties2 mem_prop =
      physical_device_.getMemoryProperties2();

  for (uint32_t i = 0; i < mem_prop.memoryProperties.memoryTypeCount; i++) {
    bool isSupported = (typeBits & (1 << i)) != 0;
    bool hasProperties =
        (mem_prop.memoryProperties.memoryTypes[i].propertyFlags &
         requiredProperties) == requiredProperties;
    if (isSupported && hasProperties) {
      return i;
    }
  }

  // fallback: host visible only
  for (uint32_t i = 0; i < mem_prop.memoryProperties.memoryTypeCount; i++) {
    bool isSupported = (typeBits & (1 << i)) != 0;
    bool hasProperties =
        (mem_prop.memoryProperties.memoryTypes[i].propertyFlags &
         vk::MemoryPropertyFlagBits::eHostVisible) ==
        vk::MemoryPropertyFlagBits::eHostVisible;
    if (isSupported && hasProperties) {
      return i;
    }
  }

  std::cerr << "No suitable memory type for buffer" << std::endl;
  std::exit(1);
}

} // namespace Device
namespace Device {
LDevice::LDevice(const PhyDevice &physical_device_) {
  const float priority = 1.0f;
  uint32_t count = 0;

  std::vector<const char *> ext_name = {
      VK_KHR_SWAPCHAIN_EXTENSION_NAME, VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME,
      VK_EXT_VERTEX_INPUT_DYNAMIC_STATE_EXTENSION_NAME};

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
}
Queue::~Queue() {}

} // namespace Device
