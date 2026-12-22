#pragma once

#include <unordered_map>
#include <string>

struct ShaderProgram {
    unsigned int renderID;
    std::unordered_map<std::string, int> locations;
};

void createShaderProgramFromFiles(ShaderProgram &shader, const std::string &vertexShaderPath, const std::string &fragmentShaderPath);
void createShaderProgram(ShaderProgram &shader, const std::string &vertexShader, const std::string &fragmentShader);
void useShaderProgram(const ShaderProgram &shader);
void unbindShaderProgram();
void deleteShaderProgram(ShaderProgram &shader);

template <typename T>
void setShaderUniform(ShaderProgram &shader, const std::string &name, const T &data);

template <typename T>
void setShaderUniformArray(ShaderProgram &shader, const std::string &name, int count, const void *data);