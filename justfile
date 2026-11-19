f_cpp := `find ./src -name '*.cpp' ! -name 'main.cpp' | tr '\n' ' '`

build:
    mkdir -p ./dist
    clang++  -I ./include -lglfw  -o ./dist/main {{f_cpp}} ./src/main.cpp

run-cpp:
    ./build/src/cpp/VulkanEngine

clean:
    rm -rf build

compile-shaders:
    glslc Shaders/shader.vert -o Shaders/vert.spv
    glslc Shaders/shader.frag -o Shaders/frag.spv

move_shaders:
    mkdir -p dist
    cp Shaders/vert.spv dist/ && cp Shaders/frag.spv dist/

run:
    ./dist/main

test-dir:
    mkdir -p test_bins

test-models: test-dir
    clang++ -std=c++20 -I ./include ./src/cpp/Models/models.cpp ./tests/cpp/models_test.cpp -o ./test_bins/model_test

run-test-models:
    ./test_bins/model_test
