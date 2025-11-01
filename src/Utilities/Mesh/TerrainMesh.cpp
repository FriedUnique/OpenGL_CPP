#include "TerrainMesh.h"
#include "Noise.h"
#include "helper.h"

TerrainMesh::TerrainMesh(TextureObject textureObject, unsigned int shaderProgram) : _meshTexture(textureObject){
	layout.Add<float>(3);
	layout.Add<float>(2);


	bool statusVBO = vertexBuffer.LoadData(_meshVertices, GL_STATIC_DRAW);
	bool statusVAO = vertexArray.AddBuffer(vertexBuffer, indicesBuffer, layout);
	bool statusIBO = indicesBuffer.LoadData(_meshIndices, GL_STATIC_DRAW);

	projectionMatrix = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);


	_modelLoc = glGetUniformLocation(shaderProgram, "model");
	_viewLoc = glGetUniformLocation(shaderProgram, "view");
	_projLoc = glGetUniformLocation(shaderProgram, "projection");

	if (_modelLoc == -1 || _viewLoc == -1 || _projLoc == -1) {
		std::cerr << "Error: One or more uniform locations not found!" << std::endl;
	}

	BuildMesh();
}

void TerrainMesh::Rotate(float degrees, glm::vec3 rotation){
	glm::vec3 gridCenter = position;

	modelMatrix = glm::translate(modelMatrix, gridCenter); // move the whole coordinate system to the center of the mesh
	modelMatrix = glm::rotate(modelMatrix, glm::radians(degrees), rotation);
	modelMatrix = glm::translate(modelMatrix, -gridCenter); // move back
}

void TerrainMesh::Translate(glm::vec3 position){

}

void TerrainMesh::BuildMesh() {
	vertexArray.RemoveBuffer(vertexBuffer);

	indicesBuffer.Unbind();

	int gridWidth = 16;  // Number of squares per side
	int gridHeight = 8;
	float squareSize = 1.0f;

	position = glm::vec3(-5.0f, -5.0f, -15.0f);

	std::vector<int> chunkData;
	chunkData.resize(gridWidth * gridWidth * gridHeight, 0);

	for (int z = 0; z <= gridWidth -1; z++) {
		for (int x = 0; x <= gridWidth-1; ++x) {
			for (int y = 0; y <= gridHeight; ++y) {
				if (noise::SingleSimplex(123, x, y, z)  + y < gridHeight * 0.5f) {
					chunkData[x + y * gridHeight + z * gridWidth * gridHeight]=1; // Place stone block
				}
			}
		}
	}

	for (int z = 0; z <= gridWidth - 1; z++) {
		for (int x = 0; x <= gridWidth - 1; ++x) {
			for (int y = 0; y <= gridHeight - 1; ++y) {

				if (chunkData[x + y * gridHeight + z * gridWidth * gridHeight] == 0) {
					continue;
				}

				std::vector<float> verts;
				verts = this->GenCubeFaces((float)x + position.x, (float)y + position.y, -z + position.z)[0];
				_meshVertices.insert(_meshVertices.end(), verts.begin(), verts.end());

				verts = this->GenCubeFaces((float)x + position.x, (float)y + position.y, -z + position.z)[1];
				_meshVertices.insert(_meshVertices.end(), verts.begin(), verts.end());

				verts = this->GenCubeFaces((float)x + position.x, (float)y + position.y, -z + position.z)[2];
				_meshVertices.insert(_meshVertices.end(), verts.begin(), verts.end());

				verts = this->GenCubeFaces((float)x + position.x, (float)y + position.y, -z + position.z)[3];
				_meshVertices.insert(_meshVertices.end(), verts.begin(), verts.end());

				verts = this->GenCubeFaces((float)x + position.x, (float)y + position.y, -z + position.z)[4];
				_meshVertices.insert(_meshVertices.end(), verts.begin(), verts.end());

				verts = this->GenCubeFaces((float)x + position.x, (float)y + position.y, -z + position.z)[5];
				_meshVertices.insert(_meshVertices.end(), verts.begin(), verts.end());
			}
		}
	}

	
	
	int vertsPerRow = 5;

	for (int i = 0; i < _meshVertices.size();i += 4) {
		_meshIndices.push_back(i);
		_meshIndices.push_back(i+3);
		_meshIndices.push_back(i+2);
		
		_meshIndices.push_back(i+2);
		_meshIndices.push_back(i+1);
		_meshIndices.push_back(i);

	}

	//for (int y = 0; y < gridSize; ++y) {
	//	for (int x = 0; x < gridSize; ++x) {
	//		// Bottom-left vertex index for this square
	//		unsigned int bottomLeft = y * vertsPerRow + x;

	//		// Triangle 1: bottom-left, bottom-right, top-left
	//		_meshIndices.push_back(bottomLeft);
	//		_meshIndices.push_back(bottomLeft + 1);
	//		_meshIndices.push_back(bottomLeft + vertsPerRow);

	//		// Triangle 2: bottom-right, top-right, top-left
	//		_meshIndices.push_back(bottomLeft + 1);
	//		_meshIndices.push_back(bottomLeft + 1 + vertsPerRow);
	//		_meshIndices.push_back(bottomLeft + vertsPerRow);
	//	}
	//}

	vertexBuffer.LoadData(_meshVertices, GL_STATIC_DRAW);
	indicesBuffer.LoadData(_meshIndices, GL_STATIC_DRAW);

	vertexArray.AddBuffer(vertexBuffer, indicesBuffer, layout);
}


std::vector<std::vector<float>> TerrainMesh::GenCubeFaces(float x, float y, float z) {
	std::vector<std::vector<float>> faces(6);

	float size = 0.5f;

	// Front face (z = -0.5)
	faces[0] = {
		-size + x, -size + y, -size + z,  0.0f, 0.0f,  // A
		 size + x, -size + y, -size + z,  1.0f, 0.0f,  // B
		 size + x,  size + y, -size + z,  1.0f, 1.0f,  // C
		-size + x,  size + y, -size + z,  0.0f, 1.0f,  // D
	};

	// Back face (z = 0.5), wound to face outwards (counter-clockwise when viewed from back)
	faces[1] = {
		 size + x, -size + y,  size + z,  0.0f, 0.0f,  // B'
		-size + x, -size + y,  size + z,  1.0f, 0.0f,  // A'
		-size + x,  size + y,  size + z,  1.0f, 1.0f,  // D'
		 size + x,  size + y,  size + z,  0.0f, 1.0f,  // C'
	};

	// Top face (y = 0.5)
	faces[2] = {
		-size + x,  size + y, -size + z,  0.0f, 0.0f,  // D
		-size + x,  size + y,  size + z,  1.0f, 0.0f,  // C
		 size + x,  size + y,  size + z,  1.0f, 1.0f,  // C'
		 size + x,  size + y, -size + z,  0.0f, 1.0f,  // D'
	};

	// Bottom face (y = -0.5), wound to face outwards
	faces[3] = {
		-size + x, -size + y, -size + z,  0.0f, 0.0f,  // A
		-size + x, -size + y,  size + z,  1.0f, 0.0f,  // A'
		 size + x, -size + y,  size + z,  1.0f, 1.0f,  // B'
		 size + x, -size + y, -size + z,  0.0f, 1.0f,  // B
	};

	// Right face (x = 0.5)
	faces[4] = {
		 size + x, -size + y, -size + z,  0.0f, 0.0f,  // B
		 size + x, -size + y,  size + z,  1.0f, 0.0f,  // B'
		 size + x,  size + y,  size + z,  1.0f, 1.0f,  // C'
		 size + x,  size + y, -size + z,  0.0f, 1.0f,  // C
	};

	// Left face (x = -0.5), wound to face outwards
	faces[5] = {
		-size + x, -size + y,  size + z,  0.0f, 0.0f,  // A'
		-size + x, -size + y, -size + z,  1.0f, 0.0f,  // A
		-size + x,  size + y, -size + z,  1.0f, 1.0f,  // D
		-size + x,  size + y,  size + z,  0.0f, 1.0f,  // D'
	};

	return faces;
}