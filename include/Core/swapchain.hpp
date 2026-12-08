#pragma once

#include "Core/device.hpp"
#include "Window/glfw_window.hpp"
#include "vulkan/vulkan.hpp"
#include <cstdint>
#include <vector>
#include <vulkan/vulkan_raii.hpp>
namespace Swapchain {

class Swapchain_ {
private:
  vk::raii::SwapchainKHR swapChain = nullptr;
  std::vector<vk::Image> images;
  std::vector<vk::raii::ImageView> imageView;

public:
  Swapchain_(Device::PhyDevice &, const Device::Surface &,
             const Device::Queue &, const Device::LDevice &,
             Windows::GlfwWindow &);
  ~Swapchain_();
  const vk::raii::SwapchainKHR &raw() const noexcept { return swapChain; };

  const vk::Image getImage(uint32_t index);
  const vk::ImageView getImageView(uint32_t index);
};

}; // namespace Swapchain
