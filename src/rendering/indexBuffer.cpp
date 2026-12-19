#include <GL/glew.h>

#include "rendering/IndexBuffer.h"
#include "rendering/Utils.h"

IndexBuffer createIndexBuffer(unsigned int count, unsigned int dataType) {
    IndexBuffer ib;
    createIndexBuffer(ib, NULL, count, dataType);
    return ib;
}

IndexBuffer createIndexBuffer(const void *data, unsigned int count, unsigned int dataType) {
    IndexBuffer ib;
    createIndexBuffer(ib, data, count, dataType);
    return ib;
}

void createIndexBuffer(IndexBuffer &ib, unsigned int count, unsigned int dataType) {
    createIndexBuffer(ib, NULL, count, dataType);
}

void createIndexBuffer(IndexBuffer &ib, const void *data, unsigned int count, unsigned int dataType) {
    ib.count = count;
    ib.dataType = dataType;

    GLCall(glGenBuffers(1, &ib.renderID));
    GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ib.renderID));
    GLCall(glBufferData(GL_ELEMENT_ARRAY_BUFFER, count * getSizeOfGLType(dataType), data, GL_STATIC_DRAW));
}

void bindIndexBuffer(const IndexBuffer &vb) {
    GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vb.renderID));
}

void unbindIndexBuffer() {
    GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0));
}

void deleteIndexBuffer(IndexBuffer &vb) {
    GLCall(glDeleteBuffers(1, &vb.renderID));
}