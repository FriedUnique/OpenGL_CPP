#pragma once
#include <glad/glad.h>
#include "TextureAtlas.h"

class TextureObject {
private:
	static GLuint _currentTextureId;

	TextureAtlas _textureAtlas;

	bool yessTest;
	GLint _textureUniformLocation;

public:

	TextureObject(TextureAtlas atlas);
	TextureObject(unsigned int textureId, unsigned int width, unsigned int height, int textureSlot, float resolution, unsigned int shaderProgram);

	void Use(unsigned int shaderProgram);

	void Delete();


	TextureAtlas GetAtlas() { return _textureAtlas; }
};



