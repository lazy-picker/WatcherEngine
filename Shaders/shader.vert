#version 450

// Vertex data comes from the vertex buffer bound by the render loop.
// Attribute locations must match the pipeline's vertex input state.
layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inColor;

// ⭐ Output to fragment shader
layout(location = 0) out vec3 fragColor;

void main() {
    vec3 invertedPos=-inPosition;
        gl_Position = vec4(invertedPos, 1.0);
    fragColor = inColor;  // Pass color to fragment shader
}
