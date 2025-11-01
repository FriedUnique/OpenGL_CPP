#include "Cube.h"


Cube::Cube(TextureObject textureObject, unsigned int shaderProgram) : _meshTexture(textureObject) {
	BufferLayout layout;
	layout.Add<float>(3);
	layout.Add<float>(2);


	bool statusVBO = vertexBuffer.LoadData(cubeVertices, GL_STATIC_DRAW);
	bool statusIBO = indicesBuffer.LoadData(cubeIndices, GL_STATIC_DRAW);
	bool statusVAO = vertexArray.AddBuffer(vertexBuffer, indicesBuffer, layout);
	if (statusIBO || statusVAO || statusVAO) {
		std::cerr << "Failed to set up VAO" << statusIBO << statusVAO << statusVAO <<  std::endl;
	}

	projectionMatrix = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);


	_modelLoc = glGetUniformLocation(shaderProgram, "model");
	_viewLoc = glGetUniformLocation(shaderProgram, "view");
	_projLoc = glGetUniformLocation(shaderProgram, "projection");

	if (_modelLoc == -1 || _viewLoc == -1 || _projLoc == -1) {
		std::cerr << "Failed to get uniform locations for Cube" << std::endl;
	}

	
}



void Cube::Rotate(float degrees, glm::vec3 rotationAxis) {
	glm::vec3 meshCenter = position;

	modelMatrix = glm::translate(modelMatrix, meshCenter); // move the whole coordinate system to the center of the mesh
	modelMatrix = glm::rotate(modelMatrix, glm::radians(degrees), rotationAxis);
	modelMatrix = glm::translate(modelMatrix, -meshCenter); // move back
}

void Cube::Translate(glm::vec3 position) {
	this->position = position;
	viewMatrix = glm::translate(viewMatrix, position);
}



