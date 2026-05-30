#include "ui/renderer/window_renderer.hpp"

#include <algorithm>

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
      m_IsReady(false),
      m_FpsFrameCounter(0),
      m_FpsWindowStart(0.0),
      m_BaseWindowTitle(config.windowTitle),
      m_IsDragging(false),
      m_DragOffsetX(0.0),
      m_DragOffsetY(0.0)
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
    glfwWindowHint(GLFW_RESIZABLE,             m_Config.resizable    ? GLFW_TRUE : GLFW_FALSE);
    glfwWindowHint(GLFW_DECORATED,             m_Config.decorated    ? GLFW_TRUE : GLFW_FALSE);
    glfwWindowHint(GLFW_FLOATING,              m_Config.floating     ? GLFW_TRUE : GLFW_FALSE);
    glfwWindowHint(GLFW_MAXIMIZED,             m_Config.maximized    ? GLFW_TRUE : GLFW_FALSE);
    glfwWindowHint(GLFW_FOCUSED,               m_Config.focused      ? GLFW_TRUE : GLFW_FALSE);
    glfwWindowHint(GLFW_TRANSPARENT_FRAMEBUFFER, m_Config.transparent ? GLFW_TRUE : GLFW_FALSE);

    GLFWmonitor *monitor = nullptr;
    int createWidth  = m_Config.windowWidth;
    int createHeight = m_Config.windowHeight;
    if (m_Config.fullscreen)
    {
        monitor = glfwGetPrimaryMonitor();
        const GLFWvidmode *mode = glfwGetVideoMode(monitor);
        createWidth  = mode->width;
        createHeight = mode->height;
        glfwWindowHint(GLFW_RED_BITS,     mode->redBits);
        glfwWindowHint(GLFW_GREEN_BITS,   mode->greenBits);
        glfwWindowHint(GLFW_BLUE_BITS,    mode->blueBits);
        glfwWindowHint(GLFW_REFRESH_RATE, mode->refreshRate);
    }

    m_Window = glfwCreateWindow(createWidth, createHeight, m_Config.windowTitle.c_str(), monitor, nullptr);
    if (m_Window == nullptr)
    {
        fmt::print("Failed to create GLFW window\n");
        glfwTerminate();
        return;
    }

    const int minW = m_Config.minWidth  > 0 ? m_Config.minWidth  : GLFW_DONT_CARE;
    const int minH = m_Config.minHeight > 0 ? m_Config.minHeight : GLFW_DONT_CARE;
    const int maxW = m_Config.maxWidth  > 0 ? m_Config.maxWidth  : GLFW_DONT_CARE;
    const int maxH = m_Config.maxHeight > 0 ? m_Config.maxHeight : GLFW_DONT_CARE;
    glfwSetWindowSizeLimits(m_Window, minW, minH, maxW, maxH);

    if (m_Config.transparent)
        glfwSetWindowOpacity(m_Window, m_Config.opacity);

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

    m_FpsWindowStart = glfwGetTime();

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

void Renderer::HandleDefaultInput()
{
    if (m_Window == nullptr)
        return;

    processInput(m_Window);

    // Client-area drag: only active for undecorated, non-fullscreen, draggable windows.
    if (!m_Config.draggable || m_Config.decorated || m_Config.fullscreen)
        return;

    const bool mouseDown = glfwGetMouseButton(m_Window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
    double cursorX = 0.0;
    double cursorY = 0.0;
    glfwGetCursorPos(m_Window, &cursorX, &cursorY);

    if (mouseDown && !m_IsDragging)
    {
        m_IsDragging  = true;
        m_DragOffsetX = cursorX;
        m_DragOffsetY = cursorY;
    }
    else if (!mouseDown)
    {
        m_IsDragging = false;
    }

    if (m_IsDragging)
    {
        int winX = 0;
        int winY = 0;
        glfwGetWindowPos(m_Window, &winX, &winY);
        glfwSetWindowPos(m_Window,
            winX + static_cast<int>(cursorX - m_DragOffsetX),
            winY + static_cast<int>(cursorY - m_DragOffsetY));
    }
}

void Renderer::BeginFrame()
{
    UpdateFramebufferSize();
    glClearColor(m_Config.clearColor.r, m_Config.clearColor.g, m_Config.clearColor.b, m_Config.clearColor.a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::EndFrame()
{
    glfwSwapBuffers(m_Window);
    glfwPollEvents();

    if (!m_Config.showFpsInTitle || m_Window == nullptr)
        return;

    ++m_FpsFrameCounter;
    const double now = glfwGetTime();
    const double elapsed = now - m_FpsWindowStart;
    const double minInterval = std::max(0.1, static_cast<double>(m_Config.fpsUpdateIntervalSeconds));
    if (elapsed < minInterval)
        return;

    const double fps = static_cast<double>(m_FpsFrameCounter) / elapsed;
    const double frameMs = 1000.0 / std::max(0.001, fps);
    const std::string title = fmt::format("{} | FPS: {:.1f} | Frame: {:.2f} ms", m_BaseWindowTitle, fps, frameMs);
    glfwSetWindowTitle(m_Window, title.c_str());

    m_FpsFrameCounter = 0;
    m_FpsWindowStart = now;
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

void Renderer::SetFullscreen(bool fullscreen)
{
    if (m_Window == nullptr || m_Config.fullscreen == fullscreen)
        return;

    m_Config.fullscreen = fullscreen;
    if (fullscreen)
    {
        GLFWmonitor *monitor = glfwGetPrimaryMonitor();
        const GLFWvidmode *mode = glfwGetVideoMode(monitor);
        glfwSetWindowMonitor(m_Window, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
    }
    else
    {
        const int x = 100;
        const int y = 100;
        glfwSetWindowMonitor(m_Window, nullptr, x, y, m_Config.windowWidth, m_Config.windowHeight, GLFW_DONT_CARE);
    }
}

bool Renderer::IsFullscreen() const
{
    return m_Window != nullptr && glfwGetWindowMonitor(m_Window) != nullptr;
}

void Renderer::SetOpacity(float opacity)
{
    if (m_Window == nullptr)
        return;
    m_Config.opacity = opacity;
    glfwSetWindowOpacity(m_Window, opacity);
}

float Renderer::GetOpacity() const
{
    return m_Window != nullptr ? glfwGetWindowOpacity(m_Window) : 1.0f;
}

void Renderer::Draw(const VertextBuffer &va, const IndexBuffer &ib, const Shader &shader) const
{
    shader.Bind();
    va.Bind();
    ib.Bind();
    glDrawElements(GL_TRIANGLES, ib.GetCount(), GL_UNSIGNED_INT, nullptr);
}