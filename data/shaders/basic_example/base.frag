#version 330 core

layout(location = 0) out vec4 f_color;

in float v_barHToWRatio;
in vec2 v_BarCoord;
in vec3 v_color;

void main() {
    vec3 color = v_color;
    vec2 barCoord = vec2(v_BarCoord.x, abs(v_BarCoord.y * v_barHToWRatio));

    float distPointY = clamp(barCoord.y, 1.0 - v_barHToWRatio, v_barHToWRatio - 1.0);
    float dist = length(vec2(barCoord.x, barCoord.y - distPointY));
    float delta = fwidth(dist);
    float alpha = 1.0 - smoothstep(1.0 - delta, 1.0, dist);
    color *= alpha;

    f_color = vec4(color, 1.0);
};