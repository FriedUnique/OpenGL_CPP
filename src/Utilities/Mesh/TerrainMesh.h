#pragma once


#include <vector>

#include "Utilities/Buffers/bufferLayout.h"
#include "Utilities/Buffers/buffer.h"

#include "Utilities/Texture/textureObject.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class TerrainMesh {

private:
    std::vector<float> _meshVertices;
    std::vector<unsigned int> _meshIndices;

    glm::mat4 modelMatrix = glm::mat4(1.0f);
    glm::mat4 viewMatrix = glm::lookAt(glm::vec3(0.0f, 0.0f, 3.0f), glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4 projectionMatrix = glm::perspective(glm::radians(45.0f), (float)800 / 600, 0.1f, 100.0f);

    glm::vec3 position = glm::vec3(0.0f);

    BufferLayout layout;
    VertexArray vertexArray;
    VertexBuffer vertexBuffer;
    IndexBuffer indicesBuffer;

    TextureObject _meshTexture;

    GLint _modelLoc, _viewLoc, _projLoc;

    bool test = false;

    bool checkGLError(const char* operation) {
        GLenum error = glGetError();
        if (error != GL_NO_ERROR) {
            std::cerr << "OpenGL error during " << operation << ": " << error << std::endl;
            return true;
        }
        return false;
    }

    std::vector<float> GenFace(float x, float y, float z);

    std::vector<std::vector<float>> GenCubeFaces(float x, float y, float z);

    bool firstFrame = true;

public:
    TerrainMesh(TextureObject meshTexture, unsigned int shaderProgram);

    void Draw(unsigned int shaderProgram) {
        if (!test) {
            vertexArray.Bind();
            indicesBuffer.Bind();
            _meshTexture.Use(shaderProgram);
            test = true;
        }


        glUniformMatrix4fv(_modelLoc, 1, GL_FALSE, glm::value_ptr(glm::scale(glm::mat4(1.0f), glm::vec3(1.0f, 1.0f, 1.0f)) * modelMatrix));
        //glUniformMatrix4fv(_viewLoc, 1, GL_FALSE, glm::value_ptr(viewMatrix));
        //glUniformMatrix4fv(_projLoc, 1, GL_FALSE, glm::value_ptr(projectionMatrix));

       
        if (firstFrame == true) {
            glDrawElements(GL_TRIANGLES, (GLsizei)_meshIndices.size(), GL_UNSIGNED_INT, nullptr);
            //checkGLError("Drawing Elements");
            firstFrame = false;
        }
        else {
            glDrawElements(GL_TRIANGLES, (GLsizei)_meshIndices.size(), GL_UNSIGNED_INT, nullptr);
        }
        

        //vertexArray.Unbind();
    }


    void BuildMesh();


    void Rotate(float degrees, glm::vec3 rotation);
    void Translate(glm::vec3 position);



};