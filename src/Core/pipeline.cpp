#include "Core/pipeline.hpp"
#include "Core/device.hpp"
#include "vulkan/vulkan.hpp"
#include <array>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <vector>

namespace Pipeline {
GraphicsPipeline::GraphicsPipeline(const Device::LDevice &logical_device,
                                   Device::PhyDevice &physical_device) {

  std::array<float, 18> vertexes = {
      0.0f,  0.5f, 0.0f, 0.5, 0.0, 0.0, //
      0.5f,  0.5f, 0.0f, 1.0, 0.0, 0.0, //
      -0.5f, 0.0f, 0.0f, 0.0, 0.0, 0.0,
  };

  constexpr uint32_t vertex_stride = sizeof(vertexes) / 3;

  vk::VertexInputBindingDescription vertex_binding_description_;
  vertex_binding_description_.setBinding(0);
  vertex_binding_description_.setStride(vertex_stride);
  vertex_binding_description_.setInputRate(vk::VertexInputRate::eVertex);

  std::array<vk::VertexInputAttributeDescription, 2> vertex_attrib_descs_;

  vk::Format image_format = physical_device.getImageFormat();

  vertex_attrib_descs_[0].setBinding(0);
  vertex_attrib_descs_[0].setLocation(0);
  vertex_attrib_descs_[0].setFormat(vk::Format::eR32G32B32Sfloat);
  vertex_attrib_descs_[0].setOffset(0);

  vertex_attrib_descs_[1].setBinding(0);
  vertex_attrib_descs_[1].setLocation(1);
  vertex_attrib_descs_[1].setFormat(vk::Format::eR32G32B32Sfloat);
  vertex_attrib_descs_[1].setOffset(3 * sizeof(float));

  vk::Viewport viewport_;
  viewport_.setHeight(480);
  viewport_.setWidth(720);
  // not defined
  vk::Rect2D scissors_;
  scissors_.setOffset(vk::Offset2D{0, 0});
  scissors_.setExtent(vk::Extent2D{720, 480});

  vk::PipelineViewportStateCreateInfo viewport_info_;
  viewport_info_.setViewportCount(1)
      .setPViewports(&viewport_)
      .setScissorCount(1)
      .setPScissors(&scissors_);

  vk::PipelineVertexInputStateCreateInfo vertex_input_state_info_;

  vertex_input_state_info_.setVertexBindingDescriptionCount(1);
  vertex_input_state_info_.setPVertexBindingDescriptions(
      &vertex_binding_description_);
  vertex_input_state_info_.setVertexAttributeDescriptionCount(
      static_cast<uint32_t>(vertex_attrib_descs_.size()));
  vertex_input_state_info_.setPVertexAttributeDescriptions(
      vertex_attrib_descs_.data());

  vk::PipelineRasterizationStateCreateInfo raster_info_;

  raster_info_
      .setLineWidth(1.0f)
      // .setCullMode(vk::CullModeFlagBits::eBack)
      .setPolygonMode(vk::PolygonMode::eFill)
      .setFrontFace(vk::FrontFace::eCounterClockwise);

  vk::PipelineMultisampleStateCreateInfo mssa_info_;
  mssa_info_.setSampleShadingEnable(false).setRasterizationSamples(
      vk::SampleCountFlagBits::e1);

  vk::PipelineInputAssemblyStateCreateInfo input_asm_info_;
  input_asm_info_.setTopology(vk::PrimitiveTopology::eTriangleFan);

  vk::PipelineColorBlendAttachmentState color_attachment_;
  color_attachment_.setBlendEnable(false).setColorWriteMask(
      vk::ColorComponentFlagBits::eA | vk::ColorComponentFlagBits::eB |
      vk::ColorComponentFlagBits::eG | vk::ColorComponentFlagBits::eR);
  vk::PipelineColorBlendStateCreateInfo color_blend_info_;
  color_blend_info_.setAttachmentCount(1).setAttachments(color_attachment_);
  std::fstream vert_file("./vert.spv",
                         std::ios::in | std::ios::binary | std::ios::ate);

  if (!vert_file.is_open()) {
    std::cerr << "Cannot open file: " << std::endl;
    std::exit(EXIT_FAILURE);
  }

  std::streamsize file_size = vert_file.tellg();
  if (file_size <= 0 || file_size % sizeof(uint32_t) != 0) {
    std::cerr << "Invalid SPIR-V file size: " << std::endl;
    std::exit(EXIT_FAILURE);
  }
  std::vector<uint32_t> vert_buff(file_size / sizeof(uint32_t));
  vert_file.seekg(0);
  if (!vert_file.read(reinterpret_cast<char *>(vert_buff.data()), file_size)) {
    std::cout << "coundlt read file" << std::endl;
  }
  std::cout << "FIrst Pcode :" << vert_buff[0] << std::endl;

  vk::ShaderModuleCreateInfo vertex_shader_info_;
  vertex_shader_info_.setCode(vert_buff);
  // vertex_shader_info_.setCodeSize(file_size);

  std::fstream frag_file("./frag.spv",
                         std::ios::in | std::ios::binary | std::ios::ate);
  if (!frag_file.is_open()) {
    std::cerr << "Cannot open file: " << std::endl;
    std::exit(EXIT_FAILURE);
  }
  file_size = frag_file.tellg();
  if (file_size <= 0 || file_size % sizeof(uint32_t) != 0) {
    std::cerr << "Invalid SPIR-V file size: " << std::endl;
    std::exit(EXIT_FAILURE);
  }
  std::vector<uint32_t> frag_buff(file_size / sizeof(uint32_t));
  frag_file.seekg(0);

  if (!frag_file.read(reinterpret_cast<char *>(frag_buff.data()), file_size)) {
    std::cout << "coundlt read file" << std::endl;
  }
  std::cout << "Size Vert" << file_size << std::endl;

  vk::ShaderModuleCreateInfo frag_shader_info_;
  frag_shader_info_.setCode(frag_buff);
  // frag_shader_info_.setCodeSize(file_size);
  vk::raii::ShaderModule vertex_shader_module_ =
      logical_device.raw().createShaderModule(vertex_shader_info_);

  vk::raii::ShaderModule frag_shader_module_ =
      logical_device.raw().createShaderModule(frag_shader_info_);

  vk::PipelineShaderStageCreateInfo vertex_shader_stage_info_{};
  vertex_shader_stage_info_.setModule(vertex_shader_module_);
  vertex_shader_stage_info_.setPName("main");
  vertex_shader_stage_info_.setStage(vk::ShaderStageFlagBits::eVertex);

  vk::PipelineShaderStageCreateInfo frag_shader_stage_info_{};
  frag_shader_stage_info_.setModule(frag_shader_module_);
  frag_shader_stage_info_.setPName("main");
  frag_shader_stage_info_.setStage(vk::ShaderStageFlagBits::eFragment);

  vk::PipelineShaderStageCreateInfo shader_stage_info_[] = {
      vertex_shader_stage_info_, frag_shader_stage_info_};

  vk::StructureChain<vk::PipelineRenderingCreateInfoKHR> chain;
  auto info = &chain.get<vk::PipelineRenderingCreateInfoKHR>();
  info->setDepthAttachmentFormat(vk::Format::eUndefined);
  info->setStencilAttachmentFormat(vk::Format::eUndefined);
  info->setColorAttachmentCount(1);
  vk::Format formats = {image_format};
  info->setPColorAttachmentFormats(&formats);

  pipeline_layout = logical_device.raw().createPipelineLayout({});

  vk::GraphicsPipelineCreateInfo graphics_pipeline_info_;
  graphics_pipeline_info_.setPNext(info)
      .setLayout(pipeline_layout)
      .setPViewportState(&viewport_info_)
      .setPInputAssemblyState(&input_asm_info_)
      .setPVertexInputState(&vertex_input_state_info_)
      .setPRasterizationState(&raster_info_)
      .setPColorBlendState(&color_blend_info_)
      .setStageCount(2)
      .setStages(shader_stage_info_)
      .setPMultisampleState(&mssa_info_);

  Pipeline = logical_device.raw().createGraphicsPipeline(
      nullptr, graphics_pipeline_info_, nullptr);

  if (Pipeline == nullptr)
    std::cout << "Pipeline failed";
}
GraphicsPipeline::~GraphicsPipeline() {}

} // namespace Pipeline
