#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in float barHeight;

out vec3 v_Normal;

uniform mat4 u_Mat;
uniform vec2 u_BarHeightRange;
uniform float u_BarSpacing;

void main() {
    v_Normal = normal;

    gl_Position = u_Mat * vec4(
        position.x + gl_InstanceID * (1.0 + u_BarSpacing),
        position.y * mix(u_BarHeightRange.x, u_BarHeightRange.y, barHeight),
        position.z, 1.0
    );
};