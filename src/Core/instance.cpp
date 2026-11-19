#include "Core/instance.hpp"
#include "vulkan/vulkan.hpp"

Instance::Instance() {
  vk::ApplicationInfo appInfo("Watcher", VK_MAKE_VERSION(1, 0, 0),
                              "Watcher Engine", VK_MAKE_VERSION(1, 0, 0),
                              VK_API_VERSION_1_3);

  const char *layers[] = {"VK_LAYER_KHRONOS_validation"};

  // Need to define the Windowing system Extension
  const char *extensions[] = {
      VK_KHR_SURFACE_EXTENSION_NAME,
      VK_EXT_DEBUG_UTILS_EXTENSION_NAME,
  };

  vk::InstanceCreateInfo createInfo({}, &appInfo, layers, extensions);

  this->instance_ = vk::raii::Instance(context, createInfo);
}

Instance::~Instance() {}
