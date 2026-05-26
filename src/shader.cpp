#include "shader.hpp"

// Include GLAD before GLFW
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <fmt/core.h>
#include "utils.hpp"


// ---------------------------------------------------------------------------
// File-local helpers
// ---------------------------------------------------------------------------



static unsigned int CompileShaderSource(const std::string &source, unsigned int shaderType)
{
    unsigned int id = glCreateShader(shaderType);
    const char *src = source.c_str();
    glShaderSource(id, 1, &src, nullptr);
    glCompileShader(id);

    int result;
    glGetShaderiv(id, GL_COMPILE_STATUS, &result);
    if (result == GL_FALSE)
    {
        int length;
        glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
        char *message = (char *)alloca(length * sizeof(char));
        glGetShaderInfoLog(id, length, &length, message);
        fmt::print("Failed to compile {} shader:\n{}\n",
                   shaderType == GL_VERTEX_SHADER ? "vertex" : "fragment", message);
        glDeleteShader(id);
        return 0;
    }
    return id;
}

// ---------------------------------------------------------------------------
// Shader
// ---------------------------------------------------------------------------

Shader::Shader(const std::string &vertexPath, const std::string &fragmentPath)
    : m_VertPath(vertexPath), m_FragPath(fragmentPath), m_RendererID(0)
{
    std::string vertSrc = ReadTextFile(vertexPath);
    std::string fragSrc = ReadTextFile(fragmentPath);
    if (!vertSrc.empty() && !fragSrc.empty())
        compileShader(vertSrc, fragSrc);
}

Shader::~Shader()
{
    glDeleteProgram(m_RendererID);
}

void Shader::Bind() const
{
    glUseProgram(m_RendererID);
}

void Shader::Unbind() const
{
    glUseProgram(0);
}

bool Shader::compileShader(const std::string &vertexSource, const std::string &fragmentSource)
{
    unsigned int program = glCreateProgram();
    unsigned int vs = CompileShaderSource(vertexSource, GL_VERTEX_SHADER);
    unsigned int fs = CompileShaderSource(fragmentSource, GL_FRAGMENT_SHADER);

    if (vs == 0 || fs == 0)
    {
        glDeleteProgram(program);
        return false;
    }

    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);
    glValidateProgram(program);

    glDeleteShader(vs);
    glDeleteShader(fs);

    m_RendererID = program;
    return true;
}

int Shader::GetUniformLocation(const std::string &name)
{
    auto it = m_UniformLocationCache.find(name);
    if (it != m_UniformLocationCache.end())
        return it->second;

    int location = glGetUniformLocation(m_RendererID, name.c_str());
    if (location == -1)
        fmt::print("Warning: uniform '{}' not found in shader\n", name);
    m_UniformLocationCache[name] = location;
    return location;
}

void Shader::SetUniform2f(const std::string &name, float v0, float v1)
{
    glUniform2f(GetUniformLocation(name), v0, v1);
}

void Shader::SetUniform4f(const std::string &name, float v0, float v1, float v2, float v3)
{
    glUniform4f(GetUniformLocation(name), v0, v1, v2, v3);
}

void Shader::SetUniform1i(const std::string &name, int v)
{
    glUniform1i(GetUniformLocation(name), v);
}

void Shader::SetUniform1f(const std::string &name, float v)
{
    glUniform1f(GetUniformLocation(name), v);
}