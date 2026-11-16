lib_engine_core:="build/src/cpp/engine_module.cpython-314-x86_64-linux-gnu.so"

build-engine:
    cmake -B build
    cmake --build build

run-cpp:
    ./build/src/cpp/VulkanEngine

run-ui:
    QT_QPA_PLATFORM=xcb uv run python src/python/main.py

clean:
    rm -rf build

clear-py:
    rm -rf .venv

install-py:
    uv sync

p-file:
     uv run pyuic5 -x ./src/python/ui/mainwindow.ui -o ./src/python/ui/__init__.py

compile-shaders:
    glslc Shaders/shader.vert -o Shaders/vert.spv
    glslc Shaders/shader.frag -o Shaders/frag.spv

move_shaders:
    mkdir -p dist
    cp Shaders/vert.spv dist/ && cp Shaders/frag.spv dist/

move-libs:
    mkdir -p dist/lib
    cp {{lib_engine_core}} dist/lib/

build: compile-shaders build-engine move-libs move_shaders
    uv run pyinstaller --onefile --add-binary "{{lib_engine_core}}:." ./src/python/main.py

run:
    ./dist/main

test-dir:
    mkdir -p test_bins

test-models: test-dir
    clang++ -std=c++20 -I ./include ./src/cpp/Models/models.cpp ./tests/cpp/models_test.cpp -o ./test_bins/model_test

run-test-models:
    ./test_bins/model_test

debug-test:
    cmake -S debug_test -B debug_test/build -DCMAKE_BUILD_TYPE=Debug
    cmake --build debug_test/build -j

run-debug-test:
    ./debug_test/debug_test
