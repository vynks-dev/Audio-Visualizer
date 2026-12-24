#version 330 core

layout(location = 0) out vec4 f_color;

in vec3 v_Normal;

// uniform vec3 lightDir;
vec3 lightDir = normalize(vec3(1.0, -1.5, -2.0));

const vec3 barColor = vec3(0.9);
const vec3 lightColor = vec3(1.0, 1.0, 1.0);
const float ambientStrength = 0.5;

void main() {
    vec3 ambient = ambientStrength * lightColor;
    vec3 diffuse = max(dot(v_Normal, -lightDir), 0.0) * lightColor;

    vec3 color = (ambient + diffuse) * barColor;

    f_color = vec4(color, 1.0);
};