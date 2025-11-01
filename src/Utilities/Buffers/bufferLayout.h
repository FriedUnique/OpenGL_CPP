#pragma once

#include <glad/glad.h>
#include <vector>
#include "types.h"

class BufferLayout {
private:
    std::vector<BufferElement> _elements;
    int _stride = 0;

public:
    BufferLayout() = default;

    BufferLayout(std::initializer_list<std::pair<VertexAttribPointerType, int>> attribs);

    ~BufferLayout();

    template <typename T>
    void Add(int count, bool normalized = false);

    const std::vector<BufferElement>& GetElements() const {
        return _elements;
    }

    int GetStride() const {
        return _stride;
    }
};
