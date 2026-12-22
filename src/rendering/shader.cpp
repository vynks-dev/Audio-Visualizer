#include <GL/glew.h>
#include <glm/glm.hpp>
#include <iostream>

#include "rendering/Shader.h"
#include "rendering/Utils.h"

unsigned int compileShader(unsigned int type, const std::string &source) {
    GLCall(unsigned int id = glCreateShader(type));
    const char* src = source.c_str();
    GLCall(glShaderSource(id, 1, &src, nullptr));
    GLCall(glCompileShader(id));

    int result;
    GLCall(glGetShaderiv(id, GL_COMPILE_STATUS, &result));
    if (!result) {
        int length;
        GLCall(glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length));
        char* message = (char*)alloca(length * sizeof(char));
        GLCall(glGetShaderInfoLog(id, length, &length, message));
        std::cout << "Failed to compile shader" << std::endl;
        std::cout << message << std::endl;
        GLCall(glDeleteShader(id));
        return 0;
    } 

    return id;
}

void createShaderProgramFromFiles(ShaderProgram &shader, const std::string &vertexShaderPath, const std::string &fragmentShaderPath) {
    std::string vertexShaderSource = readShaderFile(vertexShaderPath);
    std::string fragmenShaderSource = readShaderFile(fragmentShaderPath);
    return createShaderProgram(shader, vertexShaderSource, fragmenShaderSource);
}

void createShaderProgram(ShaderProgram &shader, const std::string &vertexShader, const std::string &fragmentShader) {
    GLCall(shader.renderID = glCreateProgram());
    GLCall(unsigned int vs = compileShader(GL_VERTEX_SHADER, vertexShader));
    GLCall(unsigned int fs = compileShader(GL_FRAGMENT_SHADER, fragmentShader));

    GLCall(glAttachShader(shader.renderID, vs));
    GLCall(glAttachShader(shader.renderID, fs));
    GLCall(glLinkProgram(shader.renderID));
    GLCall(glValidateProgram(shader.renderID));

    GLCall(glDeleteShader(vs));
    GLCall(glDeleteShader(fs));
}

void useShaderProgram(const ShaderProgram &shader) {
    GLCall(glUseProgram(shader.renderID));
}

void unbindShaderProgram() {
    GLCall(glUseProgram(0));
}

void deleteShaderProgram(ShaderProgram &shader) {
    glDeleteProgram(shader.renderID);
}

int getUniformLocation(ShaderProgram &shader, const std::string &name) {
    int location;
    if (shader.locations.find(name) == shader.locations.end()) {
        GLCall(location = glGetUniformLocation(shader.renderID, name.c_str()));
        if (location == -1) {
            std::cout << "Shader uniform location not found" << std::endl;
            ASSERT(false);
        }
        shader.locations[name] = location;
    } else {
        location = shader.locations[name];
    }

    return location;
}

template<>
void setShaderUniform<>(ShaderProgram &shader, const std::string &name, const glm::vec4 &data) {
    useShaderProgram(shader);
    GLCall(glUniform4f(getUniformLocation(shader, name), data.x, data.y, data.z, data.w));
};

template<>
void setShaderUniform<>(ShaderProgram &shader, const std::string &name, const glm::vec2 &data) {
    useShaderProgram(shader);
    GLCall(glUniform2f(getUniformLocation(shader, name), data.x, data.y));
};

template<>
void setShaderUniform<>(ShaderProgram &shader, const std::string &name, const float &data) {
    useShaderProgram(shader);
    GLCall(glUniform1f(getUniformLocation(shader, name), data));
};

template<>
void setShaderUniform<>(ShaderProgram &shader, const std::string &name, const glm::mat4 &data) {
    useShaderProgram(shader);
    GLCall(glUniformMatrix4fv(getUniformLocation(shader, name), 1, GL_FALSE, &data[0][0]));
};

template<>
void setShaderUniformArray<glm::vec3>(ShaderProgram &shader, const std::string &name, int count, const void *data) {
    useShaderProgram(shader);
    GLCall(glUniform3fv(getUniformLocation(shader, name), count, (float*)data));
}