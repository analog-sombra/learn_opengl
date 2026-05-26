#ifndef UILIB_RENDERER_HPP
#define UILIB_RENDERER_HPP

#include <string>

#include <glad/glad.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "indexbuffer.hpp"
#include "shader.hpp"
#include "ui/color.hpp"
#include "vertexbuffer.hpp"

struct RendererConfig
{
    std::string windowTitle;
    int windowWidth;
    int windowHeight;
    int openglMajorVersion;
    int openglMinorVersion;
    bool debugContext;
    bool vsync;
    Color clearColor;

    RendererConfig()
        : windowTitle("uilib"),
          windowWidth(1024),
          windowHeight(768),
          openglMajorVersion(4),
          openglMinorVersion(3),
          debugContext(true),
          vsync(true),
          clearColor(Color::FromBytes(20, 23, 31))
    {
    }
};

class Renderer
{
public:
    explicit Renderer(const RendererConfig &config = RendererConfig());
    ~Renderer();

    bool IsReady() const;
    GLFWwindow *Window() const;
    bool ShouldClose() const;
    void HandleDefaultInput() const;
    void BeginFrame();
    void EndFrame() const;
    void UpdateFramebufferSize();
    int FramebufferWidth() const;
    int FramebufferHeight() const;
    void SetClearColor(Color color);

    void Draw(const VertextBuffer &va, const IndexBuffer &ib, const Shader &shader) const;

private:
    GLFWwindow *m_Window;
    RendererConfig m_Config;
    int m_FramebufferWidth;
    int m_FramebufferHeight;
    bool m_IsReady;
};

#endif // UILIB_RENDERER_HPP