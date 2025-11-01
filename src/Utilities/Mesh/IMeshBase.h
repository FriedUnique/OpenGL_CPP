#pragma once

#include <vector>

#include "Utilities/Buffers/bufferLayout.h"
#include "Utilities/Buffers/buffer.h"

#include "Utilities/Texture/textureObject.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class IMeshBase {
private:
	const std::vector<float> _vertices;
	const std::vector<unsigned int> _indices;

	glm::mat4 translationMatrix = glm::mat4(1.0f);

	VertexArray vertexArray;
	VertexBuffer vertexBuffer;
	IndexBuffer indicesBuffer;

	TextureObject _meshTexture;

public:

	IMeshBase(const std::vector<float> vertices, const std::vector<unsigned int> indices, BufferLayout layout, TextureObject meshTexture) : _vertices(vertices), _indices(indices), _meshTexture(meshTexture) {
		bool statusVBO = vertexBuffer.LoadData(_vertices, GL_STATIC_DRAW);
		bool statusIBO = indicesBuffer.LoadData(_indices, GL_STATIC_DRAW);
		bool statusVAO = vertexArray.AddBuffer(vertexBuffer, indicesBuffer, layout);
	}

	IMeshBase(const std::vector<float> vertices, const std::vector<unsigned int> indices, BufferLayout layout) : _vertices(vertices), _indices(indices), _meshTexture(0,0,0,0){
		bool statusVBO = vertexBuffer.LoadData(_vertices, GL_STATIC_DRAW);
		bool statusIBO = indicesBuffer.LoadData(_indices, GL_STATIC_DRAW);
		bool statusVAO = vertexArray.AddBuffer(vertexBuffer, indicesBuffer, layout);
	}

	virtual void Draw(unsigned int shaderProgram);



	void SetTexture(TextureObject texture) { _meshTexture = texture; }

	int GetNumberOfIndices() { return _indices.size(); }


	//virtual void Transform(float x, float y, float z);
	//virtual void Rotate(float rads) = 0;
};