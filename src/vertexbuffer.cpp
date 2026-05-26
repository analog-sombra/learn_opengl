#include "vertexbuffer.hpp"

// Include GLAD before GLFW
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <fmt/core.h>

VertextBuffer::VertextBuffer(const void *data, unsigned int size)
{
    glGenBuffers(1, &m_RendererID);
    glBindBuffer(GL_ARRAY_BUFFER, m_RendererID);
    glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);
}

VertextBuffer::~VertextBuffer()
{
    glDeleteBuffers(1, &m_RendererID);
}

void VertextBuffer::Bind() const
{
    glBindBuffer(GL_ARRAY_BUFFER, m_RendererID);
}

void VertextBuffer::Unbind() const
{
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}
