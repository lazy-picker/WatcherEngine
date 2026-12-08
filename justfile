f_cpp := `find ./src -name '*.cpp' ! -name 'main.cpp' | tr '\n' ' '`
inc := "-I./include -I./libs/imgui -I./libs/imgui/backends/"

build:
    clang++ -g -I ./include {{inc}}  -o ./build/main {{f_cpp}} ./src/main.cpp -lglfw -lvulkan

run-cpp:
    ./build/src/cpp/VulkanEngine

clean:
    rm -rf build

compile-shaders:
    glslc Shaders/shader.vert -o Shaders/vert.spv
    glslc Shaders/shader.frag -o Shaders/frag.spv

move_shaders:
    cp Shaders/vert.spv build/ && cp Shaders/frag.spv build/

run:
    ./build/main

test-dir:
    mkdir -p test_bins

test: test-dir
    clang++ -g {{inc}} -o ./test_bins/model_test ./tests/cpp/models_test.cpp ./libs/imgui/imgui.cpp ./libs/imgui/imgui_draw.cpp ./libs/imgui/imgui_tables.cpp ./libs/imgui/imgui_widgets.cpp ./libs/imgui/backends/imgui_impl_glfw.cpp ./libs/imgui/backends/imgui_impl_opengl3.cpp -lglfw -lGL

run-test:
    ./test_bins/model_test
