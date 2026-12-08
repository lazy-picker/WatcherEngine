#pragma once

#include "Core/device.hpp"
#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan_raii.hpp>
namespace Pipeline {
class GraphicsPipeline {
private:
  vk::raii::Pipeline Pipeline = nullptr;
  vk::raii::PipelineLayout pipeline_layout = nullptr;

public:
  GraphicsPipeline(const Device::LDevice &, Device::PhyDevice &);
  ~GraphicsPipeline();

  static vk::PipelineRenderingCreateInfo renderingInfo() {
    vk::PipelineRenderingCreateInfo pipeline_rendering_info;
    pipeline_rendering_info.setColorAttachmentCount(0);
    return pipeline_rendering_info;
  }

  const vk::raii::Pipeline &raw() const noexcept { return Pipeline; }
};

class Commands {
private:
public:
};

}; // namespace Pipeline
