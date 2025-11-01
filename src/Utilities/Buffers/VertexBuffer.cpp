#include "buffer.h"
#include <GLFW/glfw3.h>

VertexBuffer::VertexBuffer() {
    glGenBuffers(1, &_bufferId); // Generate buffer ID
}

bool VertexBuffer::LoadData(const std::vector<float>& indices, GLenum usage) {
    Bind();
    glBufferData(GL_ARRAY_BUFFER, indices.size() * sizeof(float), indices.data(), usage);
    return isGLError(); // defined in header
}

void VertexBuffer::Bind() {
    glBindBuffer(GL_ARRAY_BUFFER, _bufferId);
}

void VertexBuffer::Unbind() {
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}