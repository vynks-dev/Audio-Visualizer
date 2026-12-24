#pragma once

#include <glm/glm.hpp>

#include "rendering/VertexArray.h"
#include "rendering/IndexBuffer.h"
#include "rendering/Shader.h"

void initRendering3D();
void setScreenColor(glm::vec3 color);
void clearScreen();
void clearScreenDepthBuffer();
void renderElements(const VertexArray &vao, const IndexBuffer &ib, const ShaderProgram &shader);
void renderElementsInstanced(const VertexArray &vao, const IndexBuffer &ib, const ShaderProgram &shader, int instanceCount);