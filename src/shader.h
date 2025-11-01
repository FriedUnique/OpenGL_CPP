#pragma once

#include <unordered_map>
#include <string>

class Shader {
private:
    unsigned int id;

public:
    Shader(const std::string& vertexSource, const std::string& fragmentSource);
    ~Shader();

    void Bind() const;
    void Unbind() const;
    unsigned int GetProgram() const;
    std::string GetShaderFromFile(const std::string& fileSource);

private:
    void SetShaderSource(unsigned int shaderId, const std::string& shaderSource);

    unsigned int CreateShader(unsigned int shaderType, const std::string& shaderSource);
    bool CompileShader(unsigned int shaderId);
    unsigned int CreateProgram(unsigned int vertexShaderId, unsigned int fragmentShaderId);
    bool LinkProgram(unsigned int id);
};