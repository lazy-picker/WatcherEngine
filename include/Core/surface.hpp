#pragma once

#include <vulkan/vulkan_raii.hpp>
class Surface {
private:
  vk::raii::SurfaceKHR surface = nullptr;

public:
  Surface();
  ~Surface();
  const vk::raii::SurfaceKHR &raw() const noexcept { return surface; };
};
