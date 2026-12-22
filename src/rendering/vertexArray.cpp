#include <GL/glew.h>
#include <glm/glm.hpp>

#include "rendering/VertexArray.h"
#include "rendering/VertexBuffer.h"
#include "rendering/Utils.h"

VertexArray createVertexArray() {
    VertexArray vao;
    createVertexArray(vao);
    return vao;
}

void createVertexArray(VertexArray &vao) {
    vao.attributeCount = 0;
    GLCall(glGenVertexArrays(1, &vao.renderID));
}

void bindVertexArray(const VertexArray &vao) {
    GLCall(glBindVertexArray(vao.renderID));
}

void deleteVertexArray(VertexArray &vao) {
    GLCall(glDeleteVertexArrays(1, &vao.renderID));
}


VertexBufferLayout createVertexBufferLayout() {
    VertexBufferLayout layout;
    layout.stride = 0;
    return layout;
}

void addBufferToVertexArray(VertexArray &vao, const VertexBuffer &vb, const VertexBufferLayout &layout, bool isInstantiated) {
    bindVertexArray(vao);
    bindVertexBuffer(vb);

    unsigned int currentOffset = 0;
    unsigned int currentIdx = vao.attributeCount;
    for (const VertexBufferElement &e : layout.elements) {
        GLCall(glEnableVertexAttribArray(currentIdx));
        GLCall(glVertexAttribPointer(currentIdx, e.count, e.type, e.normalized, layout.stride, (const void*)(uintptr_t)currentOffset));
        currentOffset += getSizeOfGLType(e.type) * e.count;
        
        if (isInstantiated) {
            GLCall(glVertexAttribDivisor(currentIdx, 1));
        }

        currentIdx++;
    }

    vao.attributeCount += layout.elements.size();
}

template<>
void addVertexAttrib<glm::vec4>(VertexBufferLayout &layout, bool normalized) {
    layout.elements.push_back({4, GL_FLOAT, normalized});
    layout.stride += getSizeOfGLType(GL_FLOAT) * 4;
}

template<>
void addVertexAttrib<glm::vec3>(VertexBufferLayout &layout, bool normalized) {
    layout.elements.push_back({3, GL_FLOAT, normalized});
    layout.stride += getSizeOfGLType(GL_FLOAT) * 3;
}

template<>
void addVertexAttrib<glm::vec2>(VertexBufferLayout &layout, bool normalized) {
    layout.elements.push_back({2, GL_FLOAT, normalized});
    layout.stride += getSizeOfGLType(GL_FLOAT) * 2;
}

template<>
void addVertexAttrib<glm::vec1>(VertexBufferLayout &layout, bool normalized) {
    layout.elements.push_back({1, GL_FLOAT, normalized});
    layout.stride += getSizeOfGLType(GL_FLOAT) * 1;
}

template<>
void addVertexAttrib<float>(VertexBufferLayout &layout, unsigned int count, bool normalized) {
    layout.elements.push_back({count, GL_FLOAT, normalized});
    layout.stride += getSizeOfGLType(GL_FLOAT) * count;
}

template<>
void addVertexAttrib<unsigned char>(VertexBufferLayout &layout, unsigned int count, bool normalized) {
    layout.elements.push_back({count, GL_UNSIGNED_BYTE, normalized});
    layout.stride += getSizeOfGLType(GL_UNSIGNED_BYTE) * count;
}