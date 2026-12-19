#pragma once

struct IndexBuffer {
    unsigned int renderID;
    unsigned int count;
    unsigned int dataType;
};


IndexBuffer createIndexBuffer(unsigned int count, unsigned int dataType);
IndexBuffer createIndexBuffer(const void *data, unsigned int count, unsigned int dataType);
void createIndexBuffer(IndexBuffer &ib, unsigned int count, unsigned int dataType);
void createIndexBuffer(IndexBuffer &ib, const void *data, unsigned int count, unsigned int dataType);
void bindIndexBuffer(const IndexBuffer &vb);
void unbindIndexBuffer();
void deleteIndexBuffer(IndexBuffer &vb);