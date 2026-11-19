#include "backend/backend.hpp"
#include "Core/device.hpp"
#include "Core/instance.hpp"
#include "Window/window.hpp"

#include <iostream>
#include <memory>

Backend::Backend()
    : window(std::make_unique<Window>()),
      instance(std::make_unique<Instance>()),
      physicalDevice(std::make_unique<Device::PhyDevice>(*instance.get())),
      logicalDevice(std::make_unique<Device::LDevice>(*physicalDevice.get())),
      queue(std::make_unique<Device::Queue>(*physicalDevice.get(),
                                            *logicalDevice.get())) {}

Backend::~Backend() {}
void Backend::Run() { std::cout << "Running the backend \n"; }
