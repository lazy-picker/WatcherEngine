#include "Core/renderloop.hpp"
#include "Core/device.hpp"
#include "Core/swapchain.hpp"
#include "Window/glfw_window.hpp"
#include "imgui_impl_vulkan.h"
#include "vulkan/vulkan.hpp"
#include <GLFW/glfw3.h>
#include <array>
#include <cstdint>

#include <cstring>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_raii.hpp>

RenderLoop::RenderLoop(const Windows::GlfwWindow &glfwWindow,
                       const Device::LDevice &logicalDevice,
                       Device::PhyDevice &physicalDevice,
                       const Device::Queue &queue,
                       Swapchain::Swapchain_ &swapChain,
                       Pipeline::GraphicsPipeline &graphicsPipeline,
                       Windows::ImguiWindow &ImguiWindow)

    : glfw_window(glfwWindow), logicalDevice(logicalDevice),
      physicalDevice(physicalDevice), queue(queue), swapChain(swapChain),
      graphicsPipeline(graphicsPipeline), ImguiWindow(ImguiWindow) {

  vk::CommandPoolCreateInfo command_pool_info_;
  command_pool_info_.setQueueFamilyIndex(queue.getGraphicsQueueFIndex());

  commandPool = logicalDevice.raw().createCommandPool(command_pool_info_);

  vk::CommandBufferAllocateInfo command_buffer_info;
  command_buffer_info.setCommandBufferCount(1);
  command_buffer_info.setCommandPool(commandPool);
  command_buffer_info.setLevel(vk::CommandBufferLevel::ePrimary);

  this->commandBuffer = std::move(
      logicalDevice.raw().allocateCommandBuffers(command_buffer_info).front());
  //   vk::SemaphoreTypeCreateInfo timeline_semaphore;
  //   timeline_semaphore.setSemaphoreType(vk::SemaphoreType::eTimeline)
  //       .setInitialValue(0);
  //
  vk::SemaphoreCreateInfo semaphore_info_;
  // semaphore_info_.setPNext(timeline_semaphore);
  ImageReady = logicalDevice.raw().createSemaphore(semaphore_info_);
  RederingImage = logicalDevice.raw().createSemaphore(semaphore_info_);

  std::array<float, 18> vertexes = {
      -0.5f, 0.0f, 0.0f, 1.0,  0.0, 0.0, //
      0.0f,  0.5f, 0.0f, 0.0f, 0.5, 0.0, //
      0.5f,  0.0f, 0.0f, 0.0f, 0.0, 0.5, //
  };
  const uint32_t queue_index_ = queue.getGraphicsQueueFIndex();
  vk::BufferCreateInfo buffer_info_;
  buffer_info_.setQueueFamilyIndexCount(1)
      .setQueueFamilyIndices(queue_index_)
      .setSharingMode(vk::SharingMode::eExclusive)
      .setUsage(vk::BufferUsageFlagBits::eVertexBuffer)
      .setSize(sizeof(vertexes));

  buffer = logicalDevice.raw().createBuffer(buffer_info_);

  vk::BufferMemoryRequirementsInfo2 buf_mem_req_;
  buf_mem_req_.setBuffer(buffer);
  vk::MemoryRequirements2 mem_req =
      logicalDevice.raw().getBufferMemoryRequirements2(buf_mem_req_);

  vk::MemoryAllocateInfo mem_alloc_info_;
  mem_alloc_info_.setAllocationSize(mem_req.memoryRequirements.size)
      .setMemoryTypeIndex(physicalDevice.getMemoryType(
          mem_req.memoryRequirements.memoryTypeBits));

  bufferMemory = logicalDevice.raw().allocateMemory(mem_alloc_info_);
  buffer.bindMemory(bufferMemory, 0);

  void *data = bufferMemory.mapMemory(0, mem_req.memoryRequirements.size);
  memcpy(data, vertexes.data(), sizeof(vertexes));
}
RenderLoop::~RenderLoop() { logicalDevice.raw().waitIdle(); }

void RenderLoop::startRenderLoop() {
  vk::ResultValue<uint32_t> index =
      swapChain.raw().acquireNextImage(UINT64_MAX, *ImageReady);

  commandBuffer.begin({});
  vk::DeviceSize vertex_buffer_offset = 0;

  vk::ImageSubresourceRange image_range;
  image_range.setAspectMask(vk::ImageAspectFlagBits::eColor);
  image_range.setBaseArrayLayer(0);
  image_range.setLayerCount(VK_REMAINING_ARRAY_LAYERS);
  image_range.setLevelCount(VK_REMAINING_MIP_LEVELS);
  image_range.setBaseMipLevel(0);

  vk::ImageMemoryBarrier2KHR image_barrier_info;
  image_barrier_info.setSrcStageMask(vk::PipelineStageFlagBits2::eNone)
      .setSrcAccessMask(vk::AccessFlags2KHR::BitsType::eNone)
      .setDstStageMask(vk::PipelineStageFlagBits2::eColorAttachmentOutput)
      .setDstAccessMask(vk::AccessFlagBits2::eColorAttachmentWrite)
      .setOldLayout(vk::ImageLayout::eUndefined)
      .setNewLayout(vk::ImageLayout::eColorAttachmentOptimal)
      .setImage(swapChain.getImage(index.value))
      .setSubresourceRange(image_range);

  vk::DependencyInfo dependency_info;
  dependency_info.setImageMemoryBarrierCount(1).setImageMemoryBarriers(
      image_barrier_info);

  commandBuffer.pipelineBarrier2(dependency_info);

  vk::ClearValue clear_value{};
  clear_value.color =
      vk::ClearColorValue(std::array<float, 4>{0.0f, 0.0f, 0.0f, 0.0f});

  vk::RenderingAttachmentInfo rendering_attachment_info;
  rendering_attachment_info.setImageView(swapChain.getImageView(index.value))
      .setImageLayout(vk::ImageLayout::eColorAttachmentOptimal)
      .setLoadOp(vk::AttachmentLoadOp::eClear)
      .setStoreOp(vk::AttachmentStoreOp::eStore)
      .setClearValue(clear_value);

  vk::RenderingInfo rendering_info_;
  rendering_info_.setColorAttachmentCount(1)
      .setColorAttachments(rendering_attachment_info)
      .setRenderArea({{0, 0}, {720, 480}})
      .setLayerCount(1);

  commandBuffer.beginRendering(rendering_info_);

  // ImGui_ImplVulkan_RenderDrawData(ImguiWindow.getDrawdata(),
  //                                 static_cast<VkCommandBuffer>(*commandBuffer),
  //                                 nullptr);
  commandBuffer.bindVertexBuffers(0, *buffer, vertex_buffer_offset);

  commandBuffer.bindPipeline(vk::PipelineBindPoint::eGraphics,
                             graphicsPipeline.raw());
  commandBuffer.draw(3, 1, 0, 0);

  commandBuffer.endRendering();

  vk::ImageMemoryBarrier2KHR present_barrier;
  present_barrier
      .setSrcStageMask(vk::PipelineStageFlagBits2::eColorAttachmentOutput)
      .setSrcAccessMask(vk::AccessFlagBits2::eColorAttachmentWrite)
      .setDstStageMask(vk::PipelineStageFlagBits2::eBottomOfPipe)
      .setDstAccessMask(vk::AccessFlags2KHR::BitsType::eNone)
      .setOldLayout(vk::ImageLayout::eColorAttachmentOptimal)
      .setNewLayout(vk::ImageLayout::ePresentSrcKHR)
      .setImage(swapChain.getImage(index.value))
      .setSubresourceRange(image_range);

  vk::DependencyInfo present_dependency_info;
  present_dependency_info.setImageMemoryBarrierCount(1).setImageMemoryBarriers(
      present_barrier);
  commandBuffer.pipelineBarrier2(present_dependency_info);

  commandBuffer.end();

  vk::CommandBufferSubmitInfo cmdbuff_sub_info;
  cmdbuff_sub_info.setCommandBuffer(*commandBuffer);

  vk::SemaphoreSubmitInfo semaphore_sub_info_;
  semaphore_sub_info_.setSemaphore(*ImageReady);
  semaphore_sub_info_.setStageMask(
      vk::PipelineStageFlagBits2::eColorAttachmentOutput);

  vk::SemaphoreSubmitInfo semaphore_wait_rendering;
  semaphore_wait_rendering.setSemaphore(*RederingImage)
      .setStageMask(vk::PipelineStageFlagBits2::eColorAttachmentOutput);

  vk::SubmitInfo2 submit_info_;
  submit_info_.setCommandBufferInfoCount(1)
      .setCommandBufferInfos(cmdbuff_sub_info)
      .setWaitSemaphoreInfoCount(1)
      .setPWaitSemaphoreInfos(&semaphore_sub_info_)
      .setSignalSemaphoreInfoCount(1)
      .setSignalSemaphoreInfos(semaphore_wait_rendering);

  queue.raw().submit2(submit_info_);

  vk::PresentInfoKHR present_info_;
  present_info_.setWaitSemaphoreCount(1)
      .setWaitSemaphores(*RederingImage)
      .setSwapchainCount(1)
      .setSwapchains(*swapChain.raw())
      .setImageIndices(index.value);

  queue.raw().presentKHR(present_info_);
}
