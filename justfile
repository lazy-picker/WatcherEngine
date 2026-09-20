build:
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
