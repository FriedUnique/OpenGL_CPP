#pragma once

#include "textureObject.h"

class TextureManager {
private:
	int textureCounter = 0;
	GLint maxTextureImages;
public:
	TextureManager();

	TextureObject Load(const char* textureName, float resolution, unsigned int shaderProgram);
};
