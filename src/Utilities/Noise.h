#pragma once
#include <glm/glm.hpp>
#include <vector>
#include <random>
#include <algorithm>

class PerlinNoise {
private:
    std::vector<glm::vec2> gradients;
    std::vector<int> permutation;
    int gridSize = 256;

public:
    PerlinNoise(unsigned int seed = 123) {
        std::mt19937 gen(seed);
        std::uniform_real_distribution<float> dist(-1.0f, 1.0f);
        gradients.resize(gridSize * gridSize);
        permutation.resize(gridSize);
        for (int i = 0; i < gridSize; ++i) {
            permutation[i] = i;
            for (int j = 0; j < gridSize; ++j) {
                gradients[i * gridSize + j] = glm::normalize(glm::vec2(dist(gen), dist(gen)));
            }
        }
        std::shuffle(permutation.begin(), permutation.end(), gen);
    }

    float getValue(float x, float y) {
        int x0 = static_cast<int>(x);
        int y0 = static_cast<int>(y);
        int x1 = x0 + 1;
        int y1 = y0 + 1;
        float fx = x - x0;
        float fy = y - y0;

        // Get gradients at four corners
        glm::vec2 g00 = getGradient(x0, y0);
        glm::vec2 g10 = getGradient(x1, y0);
        glm::vec2 g01 = getGradient(x0, y1);
        glm::vec2 g11 = getGradient(x1, y1);

        // Distance vectors
        glm::vec2 d00 = glm::vec2(fx, fy);
        glm::vec2 d10 = glm::vec2(fx - 1, fy);
        glm::vec2 d01 = glm::vec2(fx, fy - 1);
        glm::vec2 d11 = glm::vec2(fx - 1, fy - 1);

        // Dot products
        float n00 = glm::dot(g00, d00);
        float n10 = glm::dot(g10, d10);
        float n01 = glm::dot(g01, d01);
        float n11 = glm::dot(g11, d11);

        // Smoothstep interpolation
        float u = smoothstep(fx);
        float v = smoothstep(fy);
        float nx0 = lerp(n00, n10, u);
        float nx1 = lerp(n01, n11, u);
        return lerp(nx0, nx1, v);
    }

private:
    float lerp(float a, float b, float t) {
        return a + t * (b - a);
    }

    float smoothstep(float t) {
        return t * t * (3 - 2 * t);
    }

    glm::vec2 getGradient(int x, int y) {
        x = x % gridSize;
        y = y % gridSize;
        int index = permutation[(permutation[x] + y) % gridSize];
        return gradients[index];
    }
};