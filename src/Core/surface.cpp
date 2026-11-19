#include "Core/surface.hpp"
#include "vulkan/vulkan.hpp"

Surface::Surface() { vk::DisplaySurfaceCreateInfoKHR surface_info_; }
Surface::~Surface() {}
