#version 330 core

layout(location = 0) in vec3 position;

out vec3 v_Normal;

uniform mat4 u_Mat;

void main() {
    v_Normal = vec3(0.0, 1.0, 0.0);
    gl_Position = u_Mat * vec4(position, 1.0);
};