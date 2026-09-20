cmake_minimum_required(VERSION 3.10)
project(WatcherEngine)

find_package(Vulkan REQUIRED)
find_package(X11 REQUIRED)

include(FetchContent)
FetchContent_Declare(
  pybind11
  GIT_REPOSITORY https://github.com/pybind/pybind11.git
  GIT_TAG        v2.11.1
)
FetchContent_MakeAvailable(pybind11)

add_library(EngineCore STATIC
    Core/instance.cpp
    Core/command_buffer.cpp
    Shaders/shader.cpp
    Window/window.cpp
)

set_target_properties(EngineCore PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_link_libraries(EngineCore PRIVATE Vulkan::Vulkan X11::X11)
target_include_directories(EngineCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../../include)

pybind11_add_module(engine_module python/bindings.cpp)
target_link_libraries(engine_module PRIVATE EngineCore Vulkan::Vulkan X11::X11)
set_target_properties(engine_module PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../python)
