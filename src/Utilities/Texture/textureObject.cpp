#include "textureObject.h"
#include "iostream"

GLuint TextureObject::_currentTextureId = 0;

TextureObject::TextureObject(TextureAtlas atlas) {
	_textureAtlas = atlas;
}

TextureObject::TextureObject(unsigned int textureId, unsigned int width, unsigned int height, int textureSlot, float resolution, unsigned int shaderProgram){

	TextureAtlas textureAtlas(textureId, textureSlot, width, height, resolution);
	_textureAtlas = textureAtlas;

	_textureUniformLocation = glGetUniformLocation(shaderProgram, "aTexture");

}

void TextureObject::Use(unsigned int shaderProgam) {
	if (_currentTextureId == _textureAtlas.textureId) {
		return;
	}

	_currentTextureId = _textureAtlas.textureId;

	glActiveTexture(_textureAtlas.textureSlot);
	glBindTexture(GL_TEXTURE_2D, _textureAtlas.textureId);
	glUniform1i(_textureUniformLocation, _textureAtlas.textureSlot + GL_TEXTURE0);
}

void TextureObject::Delete() {
	glDeleteTextures(1, &_textureAtlas.textureId);
}
