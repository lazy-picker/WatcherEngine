#pragma once

#include <vulkan/vulkan_raii.hpp>
class Instance {
private:
  vk::raii::Context context;
  vk::raii::Instance instance_ = nullptr;

public:
  Instance();
  ~Instance();
  const vk::raii::Instance &raw() const noexcept { return instance_; }
};
