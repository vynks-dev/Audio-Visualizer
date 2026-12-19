#include <GL/glew.h>

#include "rendering/Renderer.h"
#include "rendering/Utils.h"

void clearScreen() {
    glClear(GL_COLOR_BUFFER_BIT);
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