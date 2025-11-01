#pragma once

#include <glad/glad.h>
#include <vector>
#include <iostream>
#include "types.h"

#include "bufferLayout.h"





class IBuffer {

protected:
	unsigned int _bufferId;

public:
	virtual void Bind()=0;
	virtual void Unbind()=0;

	void Delete() {
		Unbind();
		glDeleteBuffers(1, &_bufferId);
	}

	unsigned int GetBufferId() {
		return _bufferId;
	}

	bool isGLError() {
		bool hasError = false;
		while (GLenum error = glGetError()) {
			std::cout << "GL error [" << error << "]" << std::endl;
			hasError = true;
		}
		return hasError;
	}

};


class VertexBuffer : public IBuffer {
public:
	VertexBuffer();
	bool LoadData(const std::vector<float>& indices, GLenum usage);

	void Bind() override;

	void Unbind() override;
};



class IndexBuffer : public IBuffer {
public:
	IndexBuffer();
	bool LoadData(const std::vector<unsigned int>& indices, GLenum usage);

	void Bind() override;

	void Unbind() override;
};


class VertexArray : public IBuffer {
public:
	VertexArray();

	bool AddBuffer(VertexBuffer& vertexBuffer, IndexBuffer& indexBuffer, const BufferLayout& layout);
	void RemoveBuffer(VertexBuffer& vertexBuffer);

	void Bind();

	void Unbind();

	void Delete() {
		Unbind();
		glDeleteVertexArrays(1, &_bufferId);
	}
};