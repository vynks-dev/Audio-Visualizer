#include <GL/glew.h>
#include <iostream>
#include <fstream>
#include <sstream>

#include "rendering/Utils.h"

void GLClearError() {
    while (glGetError());
}

bool GLLogCall(const char* function, const char* file, int line) {
    while (GLenum error = glGetError()) {
        std::cout << "[OPENGL ERROR] (" << error << "): " << function << " " << file << ":" << line << std::endl;
        return false;
    }
    return true;
}

unsigned int getSizeOfGLType(unsigned int type) {
    switch (type) {
        case GL_FLOAT:              return 4;
        case GL_UNSIGNED_INT:       return 4;
        case GL_UNSIGNED_SHORT:     return 2;
        case GL_UNSIGNED_BYTE:      return 1;
    }
    ASSERT(false);
    return 0;
}

std::string readShaderFile(const std::string &filePath) {
    std::ifstream stream(filePath);
    std::ostringstream oss;
    oss << stream.rdbuf();
    stream.close();
    return oss.str();
}