#version 330 core

layout(location = 0) in vec2 position;
layout(location = 1) in vec2 BarCoord;
layout(location = 2) in float barHeight;

out vec2 v_BarCoord;
out float v_BarHToWRatio;
out vec3 v_Color;

uniform mat4 u_Mat;
uniform vec3[4] u_GradientColors; // BL, BR, TL, TR
uniform vec2 u_BoundingBoxFrac;
uniform float u_BarWidth;
uniform float u_BarStride;
uniform float u_AspectRatio;

void main() {
    float yPosMul = mix(u_BarWidth, u_BoundingBoxFrac.y / u_AspectRatio, barHeight);

    gl_Position = u_Mat * vec4(
        position.x + gl_InstanceID * u_BarStride,
        position.y * yPosMul,
        0.0, 1.0
    );

    v_BarCoord = BarCoord;
    v_BarHToWRatio = yPosMul / u_BarWidth;

    float colorMixFactorX = (gl_Position.x / u_BoundingBoxFrac.x + 1.0) / 2.0;
    float colorMixFactorY = (gl_Position.y / u_BoundingBoxFrac.y + 1.0) / 2.0;

    v_Color = mix(
        mix(u_GradientColors[0], u_GradientColors[1], colorMixFactorX),
        mix(u_GradientColors[2], u_GradientColors[3], colorMixFactorX),
        colorMixFactorY
    ); 
};