#pragma once

#include <vector>

#include "Utilities/Buffers/bufferLayout.h"
#include "Utilities/Buffers/buffer.h"

#include "Utilities/Texture/textureObject.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Cylinder {

private:

    const float PI = 3.14159f;
    const int segments = 12; // Number of segments around the cylinder

    std::vector<float> canVertices = {
        // Format: x, y, z, u, v
        // Top edge vertices (Y = 0.5)
        0.5f, 0.5f, 0.0f, 0.0f, 1.0f, // 0: Top edge (θ = 0)
        0.5f * cosf(2 * PI / segments), 0.5f, 0.5f * sinf(2 * PI / segments), 1.0f / segments, 1.0f, // 1
        0.5f * cosf(4 * PI / segments), 0.5f, 0.5f * sinf(4 * PI / segments), 2.0f / segments, 1.0f, // 2
        0.5f * cosf(6 * PI / segments), 0.5f, 0.5f * sinf(6 * PI / segments), 3.0f / segments, 1.0f, // 3
        0.5f * cosf(8 * PI / segments), 0.5f, 0.5f * sinf(8 * PI / segments), 4.0f / segments, 1.0f, // 4
        0.5f * cosf(10 * PI / segments), 0.5f, 0.5f * sinf(10 * PI / segments), 5.0f / segments, 1.0f, // 5
        0.5f * cosf(12 * PI / segments), 0.5f, 0.5f * sinf(12 * PI / segments), 6.0f / segments, 1.0f, // 6
        0.5f * cosf(14 * PI / segments), 0.5f, 0.5f * sinf(14 * PI / segments), 7.0f / segments, 1.0f, // 7
        0.5f * cosf(16 * PI / segments), 0.5f, 0.5f * sinf(16 * PI / segments), 8.0f / segments, 1.0f, // 8
        0.5f * cosf(18 * PI / segments), 0.5f, 0.5f * sinf(18 * PI / segments), 9.0f / segments, 1.0f, // 9
        0.5f * cosf(20 * PI / segments), 0.5f, 0.5f * sinf(20 * PI / segments), 10.0f / segments, 1.0f, // 10
        0.5f * cosf(22 * PI / segments), 0.5f, 0.5f * sinf(22 * PI / segments), 11.0f / segments, 1.0f, // 11
        // Bottom edge vertices (Y = -0.5)
        0.5f, -0.5f, 0.0f, 0.0f, 0.0f, // 12: Bottom edge (θ = 0)
        0.5f * cosf(2 * PI / segments), -0.5f, 0.5f * sinf(2 * PI / segments), 1.0f / segments, 0.0f, // 13
        0.5f * cosf(4 * PI / segments), -0.5f, 0.5f * sinf(4 * PI / segments), 2.0f / segments, 0.0f, // 14
        0.5f * cosf(6 * PI / segments), -0.5f, 0.5f * sinf(6 * PI / segments), 3.0f / segments, 0.0f, // 15
        0.5f * cosf(8 * PI / segments), -0.5f, 0.5f * sinf(8 * PI / segments), 4.0f / segments, 0.0f, // 16
        0.5f * cosf(10 * PI / segments), -0.5f, 0.5f * sinf(10 * PI / segments), 5.0f / segments, 0.0f, // 17
        0.5f * cosf(12 * PI / segments), -0.5f, 0.5f * sinf(12 * PI / segments), 6.0f / segments, 0.0f, // 18
        0.5f * cosf(14 * PI / segments), -0.5f, 0.5f * sinf(14 * PI / segments), 7.0f / segments, 0.0f, // 19
        0.5f * cosf(16 * PI / segments), -0.5f, 0.5f * sinf(16 * PI / segments), 8.0f / segments, 0.0f, // 20
        0.5f * cosf(18 * PI / segments), -0.5f, 0.5f * sinf(18 * PI / segments), 9.0f / segments, 0.0f, // 21
        0.5f * cosf(20 * PI / segments), -0.5f, 0.5f * sinf(20 * PI / segments), 10.0f / segments, 0.0f, // 22
        0.5f * cosf(22 * PI / segments), -0.5f, 0.5f * sinf(22 * PI / segments), 11.0f / segments, 0.0f, // 23
        // Top center
        0.0f, 0.5f, 0.0f, 0.5f, 0.5f, // 24: Top center
        // Bottom center
        0.0f, -0.5f, 0.0f, 0.5f, 0.5f // 25: Bottom center
    };

    std::vector<unsigned int> canIndices = {
        // Lateral surface (12 segments, each a quad made of 2 triangles)
        0, 12, 13,  13, 1, 0,   // Segment 0
        1, 13, 14,  14, 2, 1,   // Segment 1
        2, 14, 15,  15, 3, 2,   // Segment 2
        3, 15, 16,  16, 4, 3,   // Segment 3
        4, 16, 17,  17, 5, 4,   // Segment 4
        5, 17, 18,  18, 6, 5,   // Segment 5
        6, 18, 19,  19, 7, 6,   // Segment 6
        7, 19, 20,  20, 8, 7,   // Segment 7
        8, 20, 21,  21, 9, 8,   // Segment 8
        9, 21, 22,  22, 10, 9,  // Segment 9
        10, 22, 23,  23, 11, 10, // Segment 10
        11, 23, 12,  12, 0, 11,  // Segment 11 (closes the loop)
        // Top face (triangle fan)
        24, 0, 1,
        24, 1, 2,
        24, 2, 3,
        24, 3, 4,
        24, 4, 5,
        24, 5, 6,
        24, 6, 7,
        24, 7, 8,
        24, 8, 9,
        24, 9, 10,
        24, 10, 11,
        24, 11, 0,
        // Bottom face (triangle fan, reversed winding for outward normal)
        25, 12, 0,
        25, 0, 11,
        25, 11, 10,
        25, 10, 9,
        25, 9, 8,
        25, 8, 7,
        25, 7, 6,
        25, 6, 5,
        25, 5, 4,
        25, 4, 3,
        25, 3, 2,
        25, 2, 1
    };


    glm::mat4 modelMatrix = glm::mat4(1.0f);
    glm::mat4 viewMatrix = glm::mat4(1.0f);
    glm::mat4 projectionMatrix = glm::mat4(1.0f);

    glm::vec3 position = glm::vec3(0.0f);

    VertexArray vertexArray;
    VertexBuffer vertexBuffer;
    IndexBuffer indicesBuffer;

    TextureObject _meshTexture;

public:
    Cylinder(TextureObject meshTexture);

    void Draw(unsigned int shaderProgram) {
        vertexArray.Bind();
        _meshTexture.Use(shaderProgram);

        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(modelMatrix));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "view"), 1, GL_FALSE, glm::value_ptr(viewMatrix));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projectionMatrix));


        glDrawElements(GL_TRIANGLES, canIndices.size(), GL_UNSIGNED_INT, nullptr);

        modelMatrix = glm::mat4(1.0f);
    }

    void Rotate(float degrees, glm::vec3 rotationAxis);
    void Translate(glm::vec3 position);
};
