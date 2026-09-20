#include "engine/Window/window.hpp"
#include <engine/Core/instance.hpp>
#include <pybind11/pybind11.h>

namespace py = pybind11;

PYBIND11_MODULE(engine_module, m) {
  py::class_<engine::core::VulkanBackend>(m, "VulkanBackend")
      .def(py::init<engine::window::PyWindow*>())
      .def("info", &engine::core::VulkanBackend::info)
      .def("Run", &engine::core::VulkanBackend::Run)
      .def("init", &engine::core::VulkanBackend::init);

  py::class_<engine::window::PyWindow> (m,"DataObjects")
      .def(py::init<>())
      .def("setResizeSignal",&engine::window::PyWindow::setResizeSignal)
  ;

}
