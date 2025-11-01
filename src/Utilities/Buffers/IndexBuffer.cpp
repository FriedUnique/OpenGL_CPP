#include "buffer.h"
#include <GLFW/glfw3.h>

IndexBuffer::IndexBuffer() {
    glGenBuffers(1, &_bufferId); // Generate buffer ID
}

bool IndexBuffer::LoadData(const std::vector<unsigned int>& indices, GLenum usage) {
    Bind();
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), usage);
    return isGLError();
}

void IndexBuffer::Bind() {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _bufferId);
}

void IndexBuffer::Unbind() {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}