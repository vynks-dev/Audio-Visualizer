#version 330 core

layout(location = 0) in vec2 position;
layout(location = 1) in float barHeight;

uniform mat4 u_Mat;
uniform float u_BarStride;

void main() {
    gl_Position = u_Mat * vec4(
        position.x + gl_InstanceID * u_BarStride,
        position.y * max(0.006, barHeight) , 0.0, 1.0);
};