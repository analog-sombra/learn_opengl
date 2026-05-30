#ifndef UILIB_UI_RENDERER_WINDOW_RENDERER_HPP
#define UILIB_UI_RENDERER_WINDOW_RENDERER_HPP

#include <string>

#include <glad/glad.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "indexbuffer.hpp"
#include "shader.hpp"
#include "ui/utils/color.hpp"
#include "vertexbuffer.hpp"

struct RendererConfig
{
    // ---- window ----
    std::string windowTitle = "uilib";
    int windowWidth = 1024;
    int windowHeight = 768;

    // ---- window behaviour ----
    bool resizable = true;       // GLFW_RESIZABLE: user can resize the window
    bool decorated = true;       // GLFW_DECORATED: show title bar + border (isFrame)
    bool draggable = true;       // drag by client area when undecorated
    bool fullscreen = false;     // open on primary monitor; windowWidth/Height ignored
    bool floating = false;       // GLFW_FLOATING: always on top of other windows
    bool maximized = false;      // GLFW_MAXIMIZED: start in maximised state
    bool focused = true;         // GLFW_FOCUSED: grab input focus on creation
    bool transparent = false;    // GLFW_TRANSPARENT_FRAMEBUFFER: per-pixel alpha
    float opacity = 1.0f;        // overall window opacity [0.0 invisible .. 1.0 opaque]; requires transparent = true

    // ---- window size limits (0 = no limit) ----
    int minWidth = 0;
    int minHeight = 0;
    int maxWidth = 0;
    int maxHeight = 0;

    // ---- OpenGL context ----
    int openglMajorVersion = 4;
    int openglMinorVersion = 3;
    bool debugContext = true;

    // ---- rendering ----
    bool vsync = true;
    Color clearColor = Color::FromBytes(20, 23, 31);

    // ---- HUD ----
    bool showFpsInTitle = false;
    float fpsUpdateIntervalSeconds = 0.5f;
};

class Renderer
{
public:
    explicit Renderer(const RendererConfig &config = RendererConfig());
    ~Renderer();

    bool IsReady() const;
    GLFWwindow *Window() const;
    bool ShouldClose() const;
    void HandleDefaultInput();
    void BeginFrame();
    void EndFrame();
    void UpdateFramebufferSize();
    int FramebufferWidth() const;
    int FramebufferHeight() const;
    void SetClearColor(Color color);
    void SetFullscreen(bool fullscreen);
    bool IsFullscreen() const;
    void SetOpacity(float opacity);
    float GetOpacity() const;

    void Draw(const VertextBuffer &va, const IndexBuffer &ib, const Shader &shader) const;

private:
    GLFWwindow *m_Window;
    RendererConfig m_Config;
    int m_FramebufferWidth;
    int m_FramebufferHeight;
    bool m_IsReady;
    int m_FpsFrameCounter;
    double m_FpsWindowStart;
    std::string m_BaseWindowTitle;
    bool m_IsDragging;
    double m_DragOffsetX;
    double m_DragOffsetY;
};

#endif // UILIB_UI_RENDERER_WINDOW_RENDERER_HPP