#include "Window/window.hpp"
#include "Core/device.hpp"
#include "Core/instance.hpp"
#include "Core/pipeline.hpp"
#include "Window/glfw_window.hpp"

#include "imgui.cpp"
#include "imgui.h"
#include "imgui_draw.cpp"
#include "imgui_impl_glfw.cpp"
#include "imgui_impl_vulkan.cpp"
#include "imgui_impl_vulkan.h"
#include "imgui_tables.cpp"
#include "imgui_widgets.cpp"
#include "vulkan/vulkan.hpp"
#include <GL/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vulkan/vulkan_core.h>

namespace Windows {
ImguiWindow::ImguiWindow(const Windows::GlfwWindow &window,
                         const Instance &instance,
                         const Device::PhyDevice &physical_device,
                         const Device::LDevice &logical_device,
                         const Device::Queue &queue)
    : logicalDevice(*logical_device.raw()) {

  std::cout << "What " << std::endl;

  ImGui::CreateContext();
  ImGui_ImplGlfw_InitForVulkan(window.raw(), true);

  ImGui_ImplVulkan_PipelineInfo pipeline_info{};
  pipeline_info.MSAASamples = VK_SAMPLE_COUNT_1_BIT;
  pipeline_info.PipelineRenderingCreateInfo =
      Pipeline::GraphicsPipeline::renderingInfo();

  ImGui_ImplVulkan_InitInfo info_vulkan_imgui_{};
  info_vulkan_imgui_.UseDynamicRendering = true;
  info_vulkan_imgui_.ApiVersion = VK_API_VERSION_1_4;
  info_vulkan_imgui_.MinImageCount = 3;
  info_vulkan_imgui_.ImageCount = 3;
  info_vulkan_imgui_.QueueFamily = queue.getGraphicsQueueFIndex();
  info_vulkan_imgui_.Queue = *queue.raw();
  info_vulkan_imgui_.Device = *logical_device.raw();
  info_vulkan_imgui_.Instance = *instance.raw();
  info_vulkan_imgui_.PhysicalDevice = *physical_device.raw();
  info_vulkan_imgui_.PipelineInfoMain = pipeline_info;
  info_vulkan_imgui_.DescriptorPoolSize = 8;

  if (!ImGui_ImplVulkan_Init(&info_vulkan_imgui_))
    std::cout << "asd";
}

ImguiWindow::~ImguiWindow() {
  logicalDevice.waitIdle();
  ImGui_ImplVulkan_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();
}

void ImguiWindow::createIframe() {
  ImGui_ImplVulkan_NewFrame();
  ImGui_ImplGlfw_NewFrame();
  ImGui::NewFrame();

  ImGui::Begin("Hello Vulkan");
  ImGui::Text("Rendering to swapchain image");
  ImGui::End();

  ImGui::Render();
  this->drawData = ImGui::GetDrawData();
}

}; // namespace Windows
