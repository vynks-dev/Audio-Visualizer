#include <GL/glew.h>

#include "rendering/VertexBuffer.h"
#include "rendering/Utils.h"

VertexBuffer createVertexBuffer(unsigned int size, unsigned int bufferUsage) {
    VertexBuffer vb;
    createVertexBuffer(vb, NULL, size, bufferUsage);
    return vb;
}

VertexBuffer createVertexBuffer(const void *data, unsigned int size, unsigned int bufferUsage) {
    VertexBuffer vb;
    createVertexBuffer(vb, data, size, bufferUsage);
    return vb;
}

void createVertexBuffer(VertexBuffer &vb, unsigned int size, unsigned int bufferUsage) {
    createVertexBuffer(vb, NULL, size, bufferUsage);
}

void createVertexBuffer(VertexBuffer &vb, const void *data, unsigned int size, unsigned int bufferUsage) {
    GLCall(glGenBuffers(1, &vb.renderID));
    GLCall(glBindBuffer(GL_ARRAY_BUFFER, vb.renderID));
    GLCall(glBufferData(GL_ARRAY_BUFFER, size, data, bufferUsage));
}

void setVertexBufferData(VertexBuffer &vb, const void *data, unsigned int size, unsigned int offset) {
    GLCall(glBindBuffer(GL_ARRAY_BUFFER, vb.renderID));
    GLCall(glBufferSubData(GL_ARRAY_BUFFER, offset, size, data));
}

void bindVertexBuffer(const VertexBuffer &vb) {
    GLCall(glBindBuffer(GL_ARRAY_BUFFER, vb.renderID));
}

void unbindVertexBuffer() {
    GLCall(glBindBuffer(GL_ARRAY_BUFFER, 0));
}

void deleteVertexBuffer(VertexBuffer &vb) {
    GLCall(glDeleteBuffers(1, &vb.renderID));
}