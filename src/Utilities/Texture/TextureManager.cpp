#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "textureManager.h"
#include "TextureAtlas.h"
#include "Utilities/helper.h"
#include "stb_image.h"

TextureManager::TextureManager(){
    glGetIntegerv(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS, &maxTextureImages);
}

TextureObject TextureManager::Load(const char* textureName, float resolution, unsigned int shaderProgram){


    // initialize texture
    unsigned int _textureId;
    int _textureSlot = textureCounter;

    glGenTextures(1, &_textureId);
    glActiveTexture(_textureSlot + GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, _textureId);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    

    // Load texture
    int width, height, nrChannels;
    stbi_set_flip_vertically_on_load(true); // Flip texture vertically (common for OpenGL)
    unsigned char* data = stbi_load(textureName, &width, &height, &nrChannels, 0);
    if (data) {
        GLenum format = (nrChannels == 3) ? GL_RGB : GL_RGBA;
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        if (isGLError()) {
            std::cerr << "Failed to set up texture" << std::endl;
            stbi_image_free(data);

            glDeleteTextures(1, &_textureId);
            return TextureObject(-1, 0, 0, -1, resolution, shaderProgram);
        }
        std::cout << "Loaded texture: " << width << "x" << height << ", channels: " << nrChannels << std::endl;
    }
    else {
        std::cerr << "Failed to load texture: " << stbi_failure_reason() << std::endl;
        stbi_image_free(data);
        return TextureObject(-1, 0, 0, -1, resolution, shaderProgram);
    }

    stbi_image_free(data);
    textureCounter++;

    //TextureAtlas atlas(_textureId, _textureSlot, width, height, resolution);
    return TextureObject(_textureId, width, height, textureCounter, resolution, shaderProgram);
}
