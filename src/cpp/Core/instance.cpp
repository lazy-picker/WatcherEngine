#include "engine/Window/window.hpp"
#include <cstdint>
#include <glm/ext/vector_float3.hpp>
#include <ostream>
#include <sys/types.h>
#include <vector>

#define VK_USE_PLATFORM_XLIB_KHR
#include "engine/Shaders/shader.hpp"
#include "vulkan/vulkan.hpp"
#include <engine/Core/instance.hpp>
#include <iostream>
#include <set>
#include <stdexcept>
#include <vulkan/vulkan_core.h>
namespace engine::core {

static VKAPI_ATTR VkBool32 VKAPI_CALL
debugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
              VkDebugUtilsMessageTypeFlagsEXT messageType,
              const VkDebugUtilsMessengerCallbackDataEXT *pCallbackData,
              void *pUserData) {
  std::cerr << "validation layer: " << pCallbackData->pMessage << std::endl;
  return VK_FALSE;
}

VulkanBackend::VulkanBackend(engine::window::PyWindow *dataObjects) {
  this->dataObjects = dataObjects;
}

VulkanBackend::~VulkanBackend() { device.waitIdle(); }

void VulkanBackend::init(unsigned long displayPtr, unsigned long windowId) {
  createInstance();
  createSurface(reinterpret_cast<Display *>(displayPtr),
                static_cast<Window>(windowId));
  pickPhysicalDevice();
  createLogicalDevice();
  createSwapChain();
  createImageView();
  createGraphicsPipeline();
  createCommandPool();
  createSyncObjects();
}

void VulkanBackend::createInstance() {
  vk::ApplicationInfo appInfo("Watcher", VK_MAKE_VERSION(1, 0, 0),
                              "Watcher Engine", VK_MAKE_VERSION(1, 0, 0),
                              VK_API_VERSION_1_3);

  std::vector<const char *> layers = {"VK_LAYER_KHRONOS_validation"};
  std::vector<const char *> extensions = {
      VK_KHR_SURFACE_EXTENSION_NAME,
      VK_KHR_XLIB_SURFACE_EXTENSION_NAME,
      VK_EXT_DEBUG_UTILS_EXTENSION_NAME,

  };

  vk::InstanceCreateInfo createInfo({}, &appInfo, layers, extensions);

  instance = vk::raii::Instance(context, createInfo);
}

void VulkanBackend::createSurface(Display *dpy, Window window) {
  vk::XlibSurfaceCreateInfoKHR createInfo({}, dpy, window);
  surface = vk::raii::SurfaceKHR(instance, createInfo);
}

void VulkanBackend::pickPhysicalDevice() {
  vk::raii::PhysicalDevices physicalDevices(instance);
  for (const auto &dev : physicalDevices) {
    auto queueFamilies = dev.getQueueFamilyProperties();
    bool hasGraphics = false;
    bool hasPresent = false;
    uint32_t i = 0;
    for (const auto &queueFamily : queueFamilies) {
      if (queueFamily.queueFlags & vk::QueueFlagBits::eGraphics) {
        graphicsQueueFamilyIndex = i;
        hasGraphics = true;
      }
      if (dev.getSurfaceSupportKHR(i, *surface)) {
        presentQueueFamilyIndex = i;
        hasPresent = true;
      }
      if (hasGraphics && hasPresent)
        break;
      i++;
    }

    if (hasGraphics && hasPresent) {
      physicalDevice = vk::raii::PhysicalDevice(dev);
      break;
    }
  }

  if (physicalDevice == nullptr) {
    throw std::runtime_error("failed to find a suitable GPU!");
  }
}

void VulkanBackend::createLogicalDevice() {
  std::set<uint32_t> uniqueQueueFamilies = {graphicsQueueFamilyIndex,
                                            presentQueueFamilyIndex};
  std::vector<vk::DeviceQueueCreateInfo> queueCreateInfos;
  float queuePriority = 1.0f;
  for (uint32_t queueFamily : uniqueQueueFamilies) {
    queueCreateInfos.push_back(
        vk::DeviceQueueCreateInfo({}, queueFamily, 1, &queuePriority));
  }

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

  std::vector<const char *> deviceExtensions = {
      VK_KHR_SWAPCHAIN_EXTENSION_NAME, VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME,
      VK_EXT_VERTEX_INPUT_DYNAMIC_STATE_EXTENSION_NAME};

  vk::DeviceCreateInfo createInfo({}, queueCreateInfos, {}, deviceExtensions,
                                  nullptr);
  createInfo.setPNext(&featureChain.get());
  device = vk::raii::Device(physicalDevice, createInfo);
  graphicsQueue = vk::raii::Queue(device, graphicsQueueFamilyIndex, 0);
  presentQueue = vk::raii::Queue(device, presentQueueFamilyIndex, 0);
}

void engine::core::VulkanBackend::info() {
  std::vector<vk::QueueFamilyProperties2> property =
      physicalDevice.getQueueFamilyProperties2();

  std::cout
      << "Count :"
      << property[presentQueueFamilyIndex].queueFamilyProperties.queueCount
      << std::endl;
}

// needs refining
vk::SurfaceFormatKHR engine::core::VulkanBackend::getFormat() {
  std::vector<vk::SurfaceFormatKHR> format =
      physicalDevice.getSurfaceFormatsKHR(*surface);
  return format[0];
}
// needs refining
void engine::core::VulkanBackend::setSurfaceCapabilities() {
  surface_cap = physicalDevice.getSurfaceCapabilitiesKHR(*surface);
}

void engine::core::VulkanBackend::createSwapChain() {
  setSurfaceCapabilities();
  std::cout << "Image count : " << surface_cap.minImageCount << "\n";

  vk::SwapchainCreateInfoKHR swap_info;
  swap_info.setSurface(*surface);
  swap_info.setMinImageCount(surface_cap.minImageCount);
  swap_info.setImageFormat(getFormat().format);
  swap_info.setImageColorSpace(vk::ColorSpaceKHR::eSrgbNonlinear);
  swap_info.setImageExtent(surface_cap.currentExtent);
  swap_info.setImageArrayLayers(surface_cap.maxImageArrayLayers);
  swap_info.setImageUsage(vk::ImageUsageFlagBits::eColorAttachment);
  swap_info.setImageSharingMode(vk::SharingMode::eExclusive);
  // turn below ones on for sharing mode is concurrent
  // swap_info.setQueueFamilyIndexCount(1);
  // wap_info.setQueueFamilyIndices(const ArrayProxyNoTemporaries<const
  // uint32_t> &queueFamilyIndices_);
  swap_info.setPreTransform(surface_cap.currentTransform);
  swap_info.setCompositeAlpha(vk::CompositeAlphaFlagBitsKHR::eInherit);
  swap_info.setPresentMode(vk::PresentModeKHR::eFifo);
  swap_info.setClipped(VK_TRUE);

  swapChain = device.createSwapchainKHR(swap_info);
}
// void engine::core::VulkanBackend::createMssaImages(){
//     vk::ImageCreateInfo imageInfo;
//     imageInfo.setImageType(vk::ImageType::e2D);
//     imageInfo.setExtent(vk::Extent3D(viewport.width,viewport.height, 1));
//     imageInfo.setMipLevels(1);
//     imageInfo.setArrayLayers(1);
//     imageInfo.setFormat(getFormat().format);
//     imageInfo.setTiling(vk::ImageTiling::eOptimal);
//     imageInfo.setInitialLayout(vk::ImageLayout::eUndefined);
//     imageInfo.setUsage(vk::ImageUsageFlagBits::eColorAttachment |
//     vk::ImageUsageFlagBits::eTransientAttachment);
//     imageInfo.setSharingMode(vk::SharingMode::eExclusive);
//     imageInfo.setSamples(vk::SampleCountFlagBits::e2);
//     mssaImage=device.createImage(imageInfo);

// }

void engine::core::VulkanBackend::createImageView() {
  std::vector<vk::Image> swap_images = swapChain.getImages();
  vk::ImageViewCreateInfo image_info;
  image_info.setViewType(vk::ImageViewType::e2D);
  image_info.setFormat(getFormat().format);
  image_info.setSubresourceRange({vk::ImageAspectFlagBits::eColor, 0, 1, 0, 1});
  image_info.setComponents(
      {vk::ComponentSwizzle::eIdentity, vk::ComponentSwizzle::eIdentity,
       vk::ComponentSwizzle::eIdentity, vk::ComponentSwizzle::eIdentity});

  for (int i = 0; i < swap_images.size(); i++) {
    images.push_back(swap_images[i]);
    image_info.setImage(swap_images[i]);
    imageViews.push_back(device.createImageView(image_info));
  }
}

void engine::core::VulkanBackend::createGraphicsPipeline() {

  // vk::VertexInputBindingDescription vertex_bind_desc;
  // vertex_bind_desc.setBinding(0);
  // vertex_bind_desc.setStride(sizeof(triangleVertices));
  // vertex_bind_desc.setInputRate(vk::VertexInputRate::eVertex);

  // std::vector<vk::VertexInputAttributeDescription> vertex_att_desc;
  // vertex_att_desc[0].setBinding(0);
  // vertex_att_desc[0].setFormat(vk::Format::eR32G32B32Sfloat);
  // vertex_att_desc[0].setLocation(0);
  // vertex_att_desc[0].setOffset(offsetof(Vertex, pos));

  // vertex_att_desc[0].setBinding(0);
  // vertex_att_desc[0].setFormat(vk::Format::eR32G32B32Sfloat);
  // vertex_att_desc[0].setLocation(1);
  // vertex_att_desc[0].setOffset(offsetof(Vertex, color));

  // vk::PipelineVertexInputStateCreateInfo vertex_state_info;
  // vertex_state_info.setVertexBindingDescriptionCount(1);
  // vertex_state_info.setVertexBindingDescriptions(vertex_bind_desc);
  // vertex_state_info.setVertexAttributeDescriptionCount(2);
  // vertex_state_info.setVertexAttributeDescriptions(vertex_att_desc);

  vk::PipelineLayoutCreateInfo layout_info;

  vk::raii::PipelineLayout layout = device.createPipelineLayout(layout_info);

  vk::PipelineInputAssemblyStateCreateInfo input_assem_info;
  input_assem_info.setTopology(vk::PrimitiveTopology::eTriangleList);
  input_assem_info.setPrimitiveRestartEnable(false);

  vk::ShaderModuleCreateInfo shader_module_info;
  std::vector<uint32_t> vertex_shader_data = Shader::ReadShader("./vert.spv");
  shader_module_info.setPCode(vertex_shader_data.data());
  shader_module_info.setCodeSize(vertex_shader_data.size() * sizeof(uint32_t));
  vk::raii::ShaderModule vertex_shader_module =
      device.createShaderModule(shader_module_info);

  vk::PipelineShaderStageCreateInfo vertex_shader_info;
  vertex_shader_info.setStage(vk::ShaderStageFlagBits::eVertex);
  vertex_shader_info.setModule(vertex_shader_module);
  vertex_shader_info.setPName("main");

  vk::PipelineRasterizationStateCreateInfo raster_info;
  raster_info.setCullMode(vk::CullModeFlagBits::eBack);
  raster_info.setFrontFace(vk::FrontFace::eClockwise);
  raster_info.setLineWidth(1.0f);
  raster_info.setPolygonMode(vk::PolygonMode::eFill);
  raster_info.setRasterizerDiscardEnable(false);
  raster_info.setDepthClampEnable(false);
  raster_info.setDepthBiasEnable(false);

  vk::PipelineMultisampleStateCreateInfo multi_sample_info;
  multi_sample_info.setSampleShadingEnable(false);
  multi_sample_info.setRasterizationSamples(vk::SampleCountFlagBits::e1);

  viewport.setHeight(surface_cap.currentExtent.height);
  viewport.setWidth(surface_cap.currentExtent.width);
  viewport.setX(0);
  viewport.setY(0);

  scissor.setOffset({0, 0});
  scissor.setExtent(surface_cap.currentExtent);

  vk::PipelineViewportStateCreateInfo viewport_info;
  viewport_info.setViewportCount(1);
  viewport_info.setViewports(viewport);
  viewport_info.setScissorCount(1);
  viewport_info.setScissors(scissor);

  std::vector<vk::DynamicState> states;
  states.push_back(vk::DynamicState::eViewport);
  states.push_back(vk::DynamicState::eScissor);
  vk::PipelineDynamicStateCreateInfo dyn_state_info;
  dyn_state_info.setDynamicStateCount(states.size());
  dyn_state_info.setPDynamicStates(states.data());

  vk::ShaderModuleCreateInfo frag_module_info;
  std::vector<uint32_t> frag_shader_data = Shader::ReadShader("./frag.spv");
  frag_module_info.setPCode(frag_shader_data.data());
  frag_module_info.setCodeSize(frag_shader_data.size() * sizeof(uint32_t));
  vk::raii::ShaderModule frag_shader_module =
      device.createShaderModule(frag_module_info);

  vk::PipelineShaderStageCreateInfo frag_shader_info;
  frag_shader_info.setStage(vk::ShaderStageFlagBits::eFragment);
  frag_shader_info.setModule(frag_shader_module);
  frag_shader_info.setPName("main");

  vk::PipelineColorBlendAttachmentState colorBlendAttachment;
  colorBlendAttachment.setColorWriteMask(
      vk::ColorComponentFlagBits::eR | vk::ColorComponentFlagBits::eG |
      vk::ColorComponentFlagBits::eB | vk::ColorComponentFlagBits::eA);
  colorBlendAttachment.setBlendEnable(VK_FALSE);

  vk::PipelineColorBlendStateCreateInfo color_info;
  color_info.setBlendConstants({0.0f, 0.0f, 0.0f, 0.0f});
  color_info.setLogicOp(vk::LogicOp::eCopy);
  color_info.setLogicOpEnable(vk::False);
  color_info.setAttachmentCount(1);
  color_info.setPAttachments(&colorBlendAttachment);

  std::vector<vk::PipelineShaderStageCreateInfo> shaders = {vertex_shader_info,
                                                            frag_shader_info};

  vk::PipelineDepthStencilStateCreateInfo depth_info;

  vk::StructureChain<vk::PipelineRenderingCreateInfoKHR> chain;
  auto info = &chain.get<vk::PipelineRenderingCreateInfoKHR>();
  info->setDepthAttachmentFormat(vk::Format::eUndefined);
  info->setStencilAttachmentFormat(vk::Format::eUndefined);
  info->setColorAttachmentCount(1);
  vk::Format formats = {getFormat().format};
  info->setPColorAttachmentFormats(&formats);

  vk::PipelineVertexInputStateCreateInfo state;

  vk::GraphicsPipelineCreateInfo graphics_info;
  // graphics_info.setPVertexInputState(&vertex_state_info);
  graphics_info.setLayout(layout);
  graphics_info.setPInputAssemblyState(&input_assem_info);
  graphics_info.setPRasterizationState(&raster_info);
  graphics_info.setPMultisampleState(&multi_sample_info);
  graphics_info.setPViewportState(&viewport_info);
  graphics_info.setStages(shaders);
  graphics_info.setPDepthStencilState(&depth_info);
  graphics_info.setPColorBlendState(&color_info);
  graphics_info.setPNext(&chain.get());
  graphics_info.setPVertexInputState(&state);
  graphics_info.setPDynamicState(&dyn_state_info);
  graphicsPipeline = device.createGraphicsPipeline(nullptr, graphics_info);
}

void engine::core::VulkanBackend::createCommandPool() {

  vk::CommandPoolCreateInfo command_pool_info;
  command_pool_info.setQueueFamilyIndex(graphicsQueueFamilyIndex);
  command_pool_info.setFlags(
      vk::CommandPoolCreateFlagBits::eResetCommandBuffer);
  commandPool = device.createCommandPool(command_pool_info);

  vk::CommandBufferAllocateInfo command_buffer_alc_info;
  command_buffer_alc_info.setCommandBufferCount(3);
  command_buffer_alc_info.setLevel(vk::CommandBufferLevel::ePrimary);
  command_buffer_alc_info.setCommandPool(*commandPool);

  commandBuffers = device.allocateCommandBuffers(command_buffer_alc_info);

  for (int i = 0; i < commandBuffers.size(); i++) {
    commandBufferVK.push_back(*commandBuffers[i]);
  }
}

void engine::core::VulkanBackend::recordCommands(uint32_t index) {
  commandBuffers[current_index].reset();
  vk::CommandBufferBeginInfo command_buf_bg_info;
  command_buf_bg_info.setFlags(vk::CommandBufferUsageFlagBits::eOneTimeSubmit);
  commandBuffers[current_index].begin(command_buf_bg_info);

  commandBuffers[current_index].setViewport(0, viewport);
  commandBuffers[current_index].setScissor(0, scissor);

  vk::ImageSubresourceRange image_range;
  image_range.setAspectMask(vk::ImageAspectFlagBits::eColor);
  image_range.setBaseArrayLayer(0);
  image_range.setLayerCount(VK_REMAINING_ARRAY_LAYERS);
  image_range.setLevelCount(VK_REMAINING_MIP_LEVELS);
  image_range.setBaseMipLevel(0);

  vk::ImageMemoryBarrier2KHR image_barrier;
  image_barrier.setSrcStageMask(vk::PipelineStageFlagBits2::eNone);
  image_barrier.setSrcAccessMask(vk::AccessFlags2KHR::BitsType::eNone);
  image_barrier.setDstStageMask(
      vk::PipelineStageFlagBits2::eColorAttachmentOutputKHR);
  image_barrier.setDstAccessMask(vk::AccessFlagBits2::eColorAttachmentWriteKHR);
  image_barrier.setOldLayout(vk::ImageLayout::eUndefined);
  image_barrier.setNewLayout(vk::ImageLayout::eColorAttachmentOptimal);
  image_barrier.setImage(images[index]);
  image_barrier.setSubresourceRange(image_range);

  vk::DependencyInfo dep_info;
  dep_info.setImageMemoryBarrierCount(1);
  dep_info.setImageMemoryBarriers(image_barrier);

  commandBuffers[current_index].pipelineBarrier2(dep_info);

  vk::RenderingAttachmentInfo render_attach_info;
  render_attach_info.setImageView(imageViews[index]);
  render_attach_info.setImageLayout(vk::ImageLayout::eColorAttachmentOptimal);
  render_attach_info.setResolveMode(vk::ResolveModeFlagBits::eNone);
  render_attach_info.setLoadOp(vk::AttachmentLoadOp::eClear);
  render_attach_info.setStoreOp(vk::AttachmentStoreOp::eStore);
  render_attach_info.setClearValue(vk::ClearValue({0.0f, 0.0f, 0.0f, 1.0f}));

  vk::RenderingInfo render_info;
  // render_info.setFlags(vk::RenderingFlagBitsKHR::eContentsInlineKHR);
  render_info.setRenderArea(vk::Rect2D({0, 0}, surface_cap.currentExtent));
  render_info.setLayerCount(1);
  render_info.setViewMask(0);
  render_info.setColorAttachmentCount(1);
  render_info.setColorAttachments(render_attach_info);

  commandBuffers[current_index].beginRendering(render_info);
  commandBuffers[current_index].bindPipeline(vk::PipelineBindPoint::eGraphics,
                                             graphicsPipeline);

  commandBuffers[current_index].draw(3, 1, 0, 0);

  commandBuffers[current_index].endRendering();

  vk::ImageMemoryBarrier2KHR present_barrier;
  present_barrier.setSrcStageMask(
      vk::PipelineStageFlagBits2::eColorAttachmentOutputKHR);
  present_barrier.setSrcAccessMask(
      vk::AccessFlagBits2::eColorAttachmentWriteKHR);
  present_barrier.setDstStageMask(vk::PipelineStageFlagBits2::eBottomOfPipeKHR);
  present_barrier.setDstAccessMask(vk::AccessFlags2KHR::BitsType::eNone);
  present_barrier.setOldLayout(vk::ImageLayout::eColorAttachmentOptimal);
  present_barrier.setNewLayout(vk::ImageLayout::ePresentSrcKHR);
  present_barrier.setImage(images[index]);
  present_barrier.setSubresourceRange(image_range);

  vk::DependencyInfo present_dep_info;
  present_dep_info.setImageMemoryBarrierCount(1);
  present_dep_info.setImageMemoryBarriers(present_barrier);

  commandBuffers[current_index].pipelineBarrier2(present_dep_info);

  commandBuffers[current_index].end();
}

void engine::core::VulkanBackend::createSyncObjects() {
  vk::FenceCreateInfo fence_info;
  vk::SemaphoreCreateInfo semaphore_info;

  fence_info.setFlags(vk::FenceCreateFlagBits::eSignaled);

  for (int i = 0; i < 3; i++) {
    fences.push_back(device.createFence(fence_info));
    imageAvailable.push_back(device.createSemaphore(semaphore_info));
  }

  for (size_t i = 0; i < images.size(); i++) {
    imageInFlight.push_back(VK_NULL_HANDLE);
    imageInRendering.push_back(device.createSemaphore(semaphore_info));
  }
}

void engine::core::VulkanBackend::mainLoop() {
  if (dataObjects->getResizeSignal()) {
    device.waitIdle();
    images.clear();
    imageViews.clear();
    setSurfaceCapabilities();
    createSwapChain();
    createImageView();
    viewport.setHeight(surface_cap.currentExtent.height);
    viewport.setWidth(surface_cap.currentExtent.width);
    scissor.setExtent(surface_cap.minImageExtent);
    scissor.setOffset(vk::Offset2D{0, 0});
    dataObjects->setResizeSignal(false);
  }

  device.waitForFences(*fences[current_index], VK_TRUE, UINT64_MAX);

  vk::AcquireNextImageInfoKHR aquire_info;
  aquire_info.setSemaphore(*imageAvailable[current_index]);
  aquire_info.setSwapchain(*swapChain);
  aquire_info.setTimeout(UINT64_MAX);
  aquire_info.setDeviceMask(1 << 0);

  vk::ResultValue<uint32_t> result = device.acquireNextImage2KHR(aquire_info);

  uint32_t image_index = result.value;

  if (imageInFlight[image_index] != VK_NULL_HANDLE) {
    device.waitForFences(imageInFlight[image_index], VK_TRUE, UINT64_MAX);
  }

  imageInFlight[image_index] = *fences[current_index];
  device.resetFences(*fences[current_index]);

  recordCommands(image_index);

  vk::PipelineStageFlags waitStage =
      vk::PipelineStageFlagBits::eColorAttachmentOutput;

  vk::SubmitInfo submit_info;
  submit_info.setCommandBufferCount(1);
  submit_info.setPCommandBuffers(&commandBufferVK[current_index]);
  submit_info.setSignalSemaphoreCount(1);
  submit_info.setWaitSemaphoreCount(1);
  submit_info.setWaitSemaphores(*imageAvailable[current_index]);
  submit_info.setSignalSemaphores(*imageInRendering[image_index]);
  submit_info.setWaitDstStageMask(waitStage);

  graphicsQueue.submit(submit_info, *fences[current_index]);

  vk::PresentInfoKHR present_info;
  present_info.setImageIndices(image_index);
  present_info.setSwapchains(*swapChain);
  present_info.setWaitSemaphoreCount(1);
  present_info.setWaitSemaphores(*imageInRendering[image_index]);
  present_info.setSwapchainCount(1);

  (void)graphicsQueue.presentKHR(present_info);

  current_index = (current_index + 1) % 3;
}

void engine::core::VulkanBackend::Run() { mainLoop(); }

} // namespace engine::core
