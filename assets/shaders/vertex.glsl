#version 330 core

// connects to VAO at index 0
layout (location = 0) in vec3 aPos;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    // Model transfroms so we just multiply together - not add because we are doing matrix multiplication
    gl_Position = projection * view * model * vec4(aPos, 1.0f);
}