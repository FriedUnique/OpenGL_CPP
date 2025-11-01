#pragma once


class TextureAtlas {


public:
	unsigned int textureId;
	unsigned int width;
	unsigned int height;
	int textureSlot;
	float resolution;

	TextureAtlas() {

	}

	TextureAtlas(unsigned int textureId, int textureSlot, unsigned int width, unsigned int height, float resolution) {
		this->textureId = textureId;
		this->textureSlot = textureSlot;
		this->width = width;
		this->height = height;
		this->resolution = resolution;
	}

};