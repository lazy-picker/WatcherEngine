#include "Core/swapchain.hpp"
#include "Core/device.hpp"
#include "vulkan/vulkan.hpp"
#include <cstdint>
#include <vector>
#include <vulkan/vulkan_raii.hpp>

namespace Swapchain {

Swapchain_::Swapchain_(Device::PhyDevice &physical_device,
                       const Device::Surface &surface,
                       const Device::Queue &queue,
                       const Device::LDevice &logical_device,
                       Windows::GlfwWindow &glfw_widow) {
  const vk::SurfaceFormatKHR &surface_format_ =
      physical_device.getSurfaceFormat();
  const vk::SurfaceCapabilitiesKHR &surface_capabilities =
      physical_device.getCapabilities();

  int width, height;
  glfwGetFramebufferSize(glfw_widow.raw(), &width, &height);

  vk::Extent2D extent(width, height);
  vk::SwapchainCreateInfoKHR swapchain_create_info_;

  swapchain_create_info_.setSurface(surface.raw())
      .setImageFormat(surface_format_.format)
      .setPresentMode(vk::PresentModeKHR::eFifo)
      .setImageExtent(extent)
      .setImageSharingMode(vk::SharingMode::eExclusive)
      .setMinImageCount(surface_capabilities.minImageCount)
      .setImageColorSpace(surface_format_.colorSpace)
      .setImageUsage(vk::ImageUsageFlagBits::eColorAttachment)
      .setImageArrayLayers(1)
      .setPreTransform(surface_capabilities.currentTransform)
      .setCompositeAlpha(vk::CompositeAlphaFlagBitsKHR::eOpaque)
      .setClipped(true);

  swapChain = logical_device.raw().createSwapchainKHR(swapchain_create_info_);
  std::vector<vk::Image> image_s_ = swapChain.getImages();
  images.assign(image_s_.begin(), image_s_.end());

  for (int i = 0; i < images.size(); i++) {
    vk::ImageViewCreateInfo image_view_info_;

    image_view_info_.setImage(images[i])
        .setViewType(vk::ImageViewType::e2D)
        .setFormat(surface_format_.format)
        .setSubresourceRange({vk::ImageAspectFlagBits::eColor, 0, 1, 0, 1});

    imageView.push_back(logical_device.raw().createImageView(image_view_info_));
  }
}
Swapchain_::~Swapchain_() {}

const vk::Image Swapchain_::getImage(uint32_t index) { return images[index]; }

const vk::ImageView Swapchain_::getImageView(uint32_t index) {
  return imageView[index];
}
} // namespace Swapchain
