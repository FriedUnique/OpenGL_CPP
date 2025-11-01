#include "Cylinder.h"

Cylinder::Cylinder(TextureObject textureObject) : _meshTexture(textureObject) {
	BufferLayout layout;
	layout.Add<float>(3);
	layout.Add<float>(2);

	bool statusVBO = vertexBuffer.LoadData(canVertices, GL_STATIC_DRAW);
	bool statusIBO = indicesBuffer.LoadData(canIndices, GL_STATIC_DRAW);
	bool statusVAO = vertexArray.AddBuffer(vertexBuffer, indicesBuffer, layout);

	projectionMatrix = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);
}

void Cylinder::Rotate(float degrees, glm::vec3 rotationAxis)
{
	modelMatrix = glm::rotate(modelMatrix, glm::radians(degrees), rotationAxis);
}

void Cylinder::Translate(glm::vec3 position)
{
	viewMatrix = glm::translate(viewMatrix, position);
}
