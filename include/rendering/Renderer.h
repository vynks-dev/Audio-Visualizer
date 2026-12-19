#pragma once

#include "rendering/VertexArray.h"
#include "rendering/IndexBuffer.h"
#include "rendering/Shader.h"

void clearScreen();
void renderElements(const VertexArray &vao, const IndexBuffer &ib, const ShaderProgram &shader);
void renderElementsInstanced(const VertexArray &vao, const IndexBuffer &ib, const ShaderProgram &shader, int instanceCount);