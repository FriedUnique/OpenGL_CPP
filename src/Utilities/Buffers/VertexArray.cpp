#include "buffer.h"
#include <GLFW/glfw3.h>

VertexArray::VertexArray() {
    glGenVertexArrays(1, &_bufferId);
}

bool VertexArray::AddBuffer(VertexBuffer& vertexBuffer, IndexBuffer &indexBuffer, const BufferLayout& layout) {
    this->Bind(); // Explicitly call VertexArray::Bind
    vertexBuffer.Bind();
    indexBuffer.Bind();
    

    // Configure vertex attributes
    size_t offset = 0;
    for (size_t i = 0; i < layout.GetElements().size(); ++i) {
        const auto& element = layout.GetElements()[i];
        glEnableVertexAttribArray(i);

        // set the attributes
        glVertexAttribPointer(i, element.Count, static_cast<GLenum>(element.Type),
            element.Normalized ? GL_TRUE : GL_FALSE,
            layout.GetStride(),
            reinterpret_cast<void*>(offset));

        offset += element.Count * GetSizeOfVertexAttribPointerType(element.Type); // Adjust based on type
    }
    return isGLError();
}

void VertexArray::RemoveBuffer(VertexBuffer& vertexBuffer)
{
    vertexBuffer.Unbind();
    this->Unbind();
}

void VertexArray::Bind() {
    glBindVertexArray(_bufferId);
}

void VertexArray::Unbind() {
    glBindVertexArray(0);
}