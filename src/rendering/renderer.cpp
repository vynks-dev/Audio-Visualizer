#include <GL/glew.h>

#include "rendering/Renderer.h"
#include "rendering/Utils.h"

void initRendering3D() {
    GLCall(glEnable(GL_DEPTH_TEST));
    GLCall(glEnable(GL_CULL_FACE));
}

void setScreenColor(glm::vec3 color) {
    GLCall(glClearColor(color.r, color.g, color.b, 1.0f));
}

void clearScreen() {
    GLCall(glClear(GL_COLOR_BUFFER_BIT));
}

void clearScreenDepthBuffer() {
    GLCall(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));
}

void renderElements(const VertexArray &vao, const IndexBuffer &ib, const ShaderProgram &shader) {
    bindVertexArray(vao);
    bindIndexBuffer(ib);
    useShaderProgram(shader);
    GLCall(glDrawElements(GL_TRIANGLES, ib.count, ib.dataType, nullptr));
}

void renderElementsInstanced(const VertexArray &vao, const IndexBuffer &ib, const ShaderProgram &shader, int instanceCount) {
    bindVertexArray(vao);
    bindIndexBuffer(ib);
    useShaderProgram(shader);
    GLCall(glDrawElementsInstanced(GL_TRIANGLES, ib.count, ib.dataType, nullptr, instanceCount));   
}