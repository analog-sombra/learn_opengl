
#include <cstdlib>

#include <fmt/core.h>

#include "renderer.hpp"
#include "ui/button.hpp"
#include "ui/text.hpp"

struct HomePage
{
    Text title;
    Text subtitle;
    Button primaryButton;

    HomePage()
        : title("UI library prototype", 80.0f, 56.0f, 38.0f, Color::FromBytes(237, 242, 250)),
          subtitle("FreeType-backed text rendering is active.", 80.0f, 320.0f, 24.0f, Color::FromBytes(179, 191, 209)),
          primaryButton(
              80.0f,
              100.0f,
              280.0f,
              76.0f,
              Text("Click me", 0.0f, 0.0f, 26.0f, Color::White()),
              []
              {
                  ButtonStyle style;
                  style.normalColor = Color::FromBytes(38, 111, 220);
                  style.hoverColor = Color::FromBytes(52, 132, 240);
                  style.pressColor = Color::FromBytes(25, 84, 174);
                  style.radius = 18.0f;
                  return style;
              }())
    {
        primaryButton.onClick = []()
        {
            fmt::print("Button clicked\n");
        };
    }

    void Update(Renderer &renderer)
    {
        primaryButton.Update(renderer.Window());
    }

    void Render(Renderer &renderer, TextRenderer &textRenderer)
    {
        const int screenWidth = renderer.FramebufferWidth();
        const int screenHeight = renderer.FramebufferHeight();
        title.Render(textRenderer, screenWidth, screenHeight);
        subtitle.Render(textRenderer, screenWidth, screenHeight);
        primaryButton.Render(textRenderer, screenWidth, screenHeight);
    }
};

int main()
{
    RendererConfig config;
    config.windowTitle = "uilib";
    config.windowWidth = 1024;
    config.windowHeight = 768;
    config.openglMajorVersion = 4;
    config.openglMinorVersion = 3;
    config.clearColor = Color::FromBytes(20, 23, 31);

    Renderer renderer(config);
    if (!renderer.IsReady())
        return EXIT_FAILURE;

    TextRenderer textRenderer(48);
    if (!textRenderer.IsReady())
        return EXIT_FAILURE;

    HomePage homePage;
    while (!renderer.ShouldClose())
    {
        renderer.HandleDefaultInput();
        homePage.Update(renderer);
        renderer.BeginFrame();
        homePage.Render(renderer, textRenderer);
        renderer.EndFrame();
    }

    return EXIT_SUCCESS;
}

// int main(int argc, char *argv[])
// {

//     (void)argc;
//     (void)argv;

//     if (!glfwInit())
//     {
//         fmt::print("Failed to initialize GLFW\n");
//         return EXIT_FAILURE;
//     }

//     glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
//     glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
//     glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
//     glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);

//     GLFWwindow *window = glfwCreateWindow(1024, 768, "uilib", nullptr, nullptr);

//     if (!window)
//     {
//         glfwTerminate();
//         fmt::print("Failed to create GLFW window\n");
//         return EXIT_FAILURE;
//     }

//     glfwMakeContextCurrent(window);
//     glfwSwapInterval(1); // Enable vsync

//     if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
//     {
//         fmt::print("Failed to initialize GLAD\n");
//         return EXIT_FAILURE;
//     }

//     SetupOpenGLDebugCallback();

//     getOpenGLVersionInfo();

//     int fb_w{}, fb_h{};
//     glfwGetFramebufferSize(window, &fb_w, &fb_h);
//     glViewport(0, 0, fb_w, fb_h);
//     glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

//     float points[] = {
//         -0.5f,
//         -0.5f,
//         0.5f,
//         -0.5f,
//         0.5f,
//         0.5f,

//         // 0.5f, 0.5f,
//         -0.5f,
//         0.5f,
//         // -0.5f, -0.5f
//     };

//     unsigned int indices[] = {
//         0, 1, 2,
//         2, 3, 0};

//     unsigned int vao;
//     glGenVertexArrays(1, &vao);
//     glBindVertexArray(vao);

//     unsigned int buffer;
//     glGenBuffers(1, &buffer);
//     glBindBuffer(GL_ARRAY_BUFFER, buffer);
//     glBufferData(GL_ARRAY_BUFFER, sizeof(points), points, GL_STATIC_DRAW);

//     glEnableVertexAttribArray(0);
//     glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), 0);

//     unsigned int ibo;
//     glGenBuffers(1, &ibo);
//     glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
//     glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

//     std::string vertexShader = ReadTextFile("shader/triangle.vert");
//     std::string fragmentShader = ReadTextFile("shader/triangle.frag");
//     if (vertexShader.empty() || fragmentShader.empty())
//     {
//         glfwTerminate();
//         return EXIT_FAILURE;
//     }

//     unsigned int shader = CreateShader(vertexShader, fragmentShader);
//     glUseProgram(shader);

//     int location = glGetUniformLocation(shader, "u_Color");
//     glUniform4f(location, 0.8f, 0.3f, 0.2f, 1.0f);

//     // -------------------------------------------------------------------------
//     // Main loop
//     // -------------------------------------------------------------------------

//     float r = 0.0f;
//     float increment = 0.01f;
//     while (!glfwWindowShouldClose(window))
//     {
//         processInput(window);

//         glClearColor(0.12f, 0.12f, 0.14f, 1.0f);
//         glClear(GL_COLOR_BUFFER_BIT);

//         glUniform4f(location, r, 0.3f, 0.2f, 1.0f);

//         // glDrawArrays(GL_TRIANGLES, 0, 4);
//         glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);

//         if (r > 1.0f)
//             increment = -0.01f;
//         else if (r < 0.0f)
//             increment = 0.01f;
//         r += increment;

//         glfwSwapBuffers(window);
//         glfwPollEvents();
//     }
//     glDeleteProgram(shader);

//     glfwTerminate();
//     return EXIT_SUCCESS;
// }