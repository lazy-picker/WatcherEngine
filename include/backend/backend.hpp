#pragma once

#include "Core/device.hpp"
#include "Core/instance.hpp"
#include "Window/window.hpp"
#include <memory>
class Backend {
private:
  std::unique_ptr<Window> window;
  std::unique_ptr<Instance> instance;
  std::unique_ptr<Device::PhyDevice> physicalDevice;
  std::unique_ptr<Device::LDevice> logicalDevice;
  std::unique_ptr<Device::Queue> queue;

public:
  Backend();
  ~Backend();
  void Run();
};
