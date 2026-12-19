#pragma once

#include <vector>

struct VertexBuffer;

struct VertexArray {
    unsigned int renderID;
    unsigned int attributeCount;
};

struct VertexBufferElement {
    unsigned int count;
    unsigned int type;
    bool normalized;
};

struct VertexBufferLayout {
    std::vector<VertexBufferElement> elements;
    unsigned int stride;
};

VertexArray createVertexArray();
void createVertexArray(VertexArray &vao);
void bindVertexArray(const VertexArray &vao);
void deleteVertexArray(VertexArray &vao);

VertexBufferLayout createVertexBufferLayout();
void addBufferToVertexArray(VertexArray &vao, const VertexBuffer &vb, const VertexBufferLayout &layout, bool isInstantiated = false);
template <typename T>
void addVertexAttrib(VertexBufferLayout &layout, unsigned int count, bool normalized);

template <typename T>
void addVertexAttrib(VertexBufferLayout &layout, bool normalized = false);