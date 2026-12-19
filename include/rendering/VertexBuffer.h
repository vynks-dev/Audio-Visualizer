#pragma once

struct VertexBuffer {
    unsigned int renderID;
};

VertexBuffer createVertexBuffer(unsigned int size, unsigned int bufferUsage);
VertexBuffer createVertexBuffer(const void *data, unsigned int size, unsigned int bufferUsage);
void createVertexBuffer(VertexBuffer &vb, unsigned int size, unsigned int bufferUsage);
void createVertexBuffer(VertexBuffer &vb, const void *data, unsigned int size, unsigned int bufferUsage);
void setVertexBufferData(VertexBuffer &vb, const void *data, unsigned int size, unsigned int offset = 0);
void bindVertexBuffer(const VertexBuffer &vb);
void unbindVertexBuffer();
void deleteVertexBuffer(VertexBuffer &vb);