#pragma once

#include <glad/glad.h>
#include <vector>

enum class VertexAttribPointerType {
	Float = GL_FLOAT,
	UnsignedInt = GL_UNSIGNED_INT,
	UnsignedByte = GL_UNSIGNED_BYTE,
	Double = GL_DOUBLE,
	Int = GL_INT,
};

enum class MeshType {
	Square,
	Cube,
	Cylinder
};

inline int GetSizeOfVertexAttribPointerType(VertexAttribPointerType type) {
	switch (type)
	{
	case VertexAttribPointerType::Float:
		return 4;
	case VertexAttribPointerType::UnsignedInt:
		return 4;
	case VertexAttribPointerType::UnsignedByte:
		return 1;
	case VertexAttribPointerType::Double:
		return 8;
	case VertexAttribPointerType::Int:
		return 4;
	default:
		return 0;
	}
}

struct BufferElement {
	VertexAttribPointerType Type;
	int Count;
	bool Normalized;
};
