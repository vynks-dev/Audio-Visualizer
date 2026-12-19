#pragma once

#include <string>
#include <cassert>

#define ASSERT(x) if (!(x)) assert(false);
#ifdef DEBUG
    #define GLCall(x) GLClearError(); x; ASSERT(GLLogCall(#x, __FILE__, __LINE__))
#else
    #define GLCall(x) x
#endif

void GLClearError();
bool GLLogCall(const char* function, const char* file, int line);
std::string readShaderFile(const std::string &filePath);
unsigned int getSizeOfGLType(unsigned int type);