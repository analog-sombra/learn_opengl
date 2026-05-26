#ifndef __SHADER_HPP__
#define __SHADER_HPP__

#include <string>
#include <unordered_map>

class Shader
{

private:
    std::string m_VertPath;
    std::string m_FragPath;
    unsigned int m_RendererID;
    std::unordered_map<std::string, int> m_UniformLocationCache;

public:
    Shader(const std::string &vertexPath, const std::string &fragmentPath);
    ~Shader();

    void Bind() const;
    void Unbind() const;

    // set uniforms
    void SetUniform2f(const std::string &name, float v0, float v1);
    void SetUniform4f(const std::string &name, float v0, float v1, float v2, float v3);
    void SetUniform1i(const std::string &name, int v);
    void SetUniform1f(const std::string &name, float v);

private:
    int GetUniformLocation(const std::string &name);
    bool compileShader(const std::string &vertexSource, const std::string &fragmentSource);
};

#endif // __SHADER_HPP__