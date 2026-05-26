#include "renderer.hpp"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <fmt/core.h>

#include "error.hpp"
#include "info.hpp"
#include "utils.hpp"

Renderer::Renderer(const RendererConfig &config)
    : m_Window(nullptr),
      m_Config(config),
      m_FramebufferWidth(0),
      m_FramebufferHeight(0),
      m_IsReady(false)
{
    if (!glfwInit())
    {
        fmt::print("Failed to initialize GLFW\n");
        return;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, m_Config.openglMajorVersion);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, m_Config.openglMinorVersion);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, m_Config.debugContext ? GLFW_TRUE : GLFW_FALSE);

    m_Window = glfwCreateWindow(m_Config.windowWidth, m_Config.windowHeight, m_Config.windowTitle.c_str(), nullptr, nullptr);
    if (m_Window == nullptr)
    {
        fmt::print("Failed to create GLFW window\n");
        glfwTerminate();
        return;
    }

    glfwMakeContextCurrent(m_Window);
    glfwSwapInterval(m_Config.vsync ? 1 : 0);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        fmt::print("Failed to initialize GLAD\n");
        glfwDestroyWindow(m_Window);
        m_Window = nullptr;
        glfwTerminate();
        return;
    }

    SetupOpenGLDebugCallback();
    getOpenGLVersionInfo();

    UpdateFramebufferSize();
    glfwSetFramebufferSizeCallback(m_Window, framebuffer_size_callback);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    m_IsReady = true;
}

Renderer::~Renderer()
{
    if (m_Window != nullptr)
        glfwDestroyWindow(m_Window);
    glfwTerminate();
}

bool Renderer::IsReady() const
{
    return m_IsReady;
}

GLFWwindow *Renderer::Window() const
{
    return m_Window;
}

bool Renderer::ShouldClose() const
{
    return m_Window == nullptr || glfwWindowShouldClose(m_Window);
}

void Renderer::HandleDefaultInput() const
{
    if (m_Window != nullptr)
        processInput(m_Window);
}

void Renderer::BeginFrame()
{
    UpdateFramebufferSize();
    glClearColor(m_Config.clearColor.r, m_Config.clearColor.g, m_Config.clearColor.b, m_Config.clearColor.a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::EndFrame() const
{
    glfwSwapBuffers(m_Window);
    glfwPollEvents();
}

void Renderer::UpdateFramebufferSize()
{
    if (m_Window == nullptr)
        return;

    glfwGetFramebufferSize(m_Window, &m_FramebufferWidth, &m_FramebufferHeight);
    glViewport(0, 0, m_FramebufferWidth, m_FramebufferHeight);
}

int Renderer::FramebufferWidth() const
{
    return m_FramebufferWidth;
}

int Renderer::FramebufferHeight() const
{
    return m_FramebufferHeight;
}

void Renderer::SetClearColor(Color color)
{
    m_Config.clearColor = color;
}

void Renderer::Draw(const VertextBuffer &va, const IndexBuffer &ib, const Shader &shader) const
{
    shader.Bind();
    va.Bind();
    ib.Bind();
    glDrawElements(GL_TRIANGLES, ib.GetCount(), GL_UNSIGNED_INT, nullptr);
}