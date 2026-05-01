// basic include
#include <stdlib.h>
#include <stdio.h>
#include <functional>
#include <fstream>
#include <sstream>
#include <string>

// Include GLAD before GLFW
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <fmt/core.h>
using namespace std;

#define ASSERT(x) \
    if (!(x))     \
        __debugbreak();

#define GLCall(x)   \
    GlClearError(); \
    x;              \
    ASSERT(GlLogCall(#x, __FILE__, __LINE__))

static void GlClearError()
{
    while (glGetError() != GL_NO_ERROR)
        ;
}

static bool GlLogCall(const char *function, const char *file, int line)
{
    while (GLenum error = glGetError())
    {
        fmt::print("{}:{}: OpenGL error {} in function {}\n", file, line, error, function);
        return false;
    }
    return true;
}

// #define GLCall(x) \
//     GlClearError();\
//     x;\
//     GlLogCall(#x, __FILE__, __LINE__);

void framebuffer_size_callback(GLFWwindow *window, int width, int height);

void processInput(GLFWwindow *window);

void getOpenGLVersionInfo();

static std::string ReadTextFile(const std::string &path)
{
    std::ifstream in(path, std::ios::in);
    if (!in)
    {
        fmt::print("Failed to open file: {}\n", path);
        return {};
    }

    std::stringstream buffer;
    buffer << in.rdbuf();
    return buffer.str();
}

static unsigned int CompileShader(const std::string &source, unsigned int shaderType)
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

static unsigned int CreateShader(const std::string &vertexShader, const std::string &fragmentShader)
{
    unsigned int program = glCreateProgram();

    unsigned int vs = CompileShader(vertexShader, GL_VERTEX_SHADER);
    unsigned int fs = CompileShader(fragmentShader, GL_FRAGMENT_SHADER);

    glAttachShader(program, vs);
    glAttachShader(program, fs);

    glLinkProgram(program);
    glValidateProgram(program);

    glDeleteShader(vs);
    glDeleteShader(fs);
    return program;
}

int main(int argc, char *argv[])
{

    (void)argc;
    (void)argv;

    if (!glfwInit())
    {
        fmt::print("Failed to initialize GLFW\n");
        return EXIT_FAILURE;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *window = glfwCreateWindow(1024, 768, "uilib", nullptr, nullptr);

    if (!window)
    {
        glfwTerminate();
        fmt::print("Failed to create GLFW window\n");
        return EXIT_FAILURE;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // Enable vsync

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        fmt::print("Failed to initialize GLAD\n");
        return EXIT_FAILURE;
    }

    getOpenGLVersionInfo();

    int fb_w{}, fb_h{};
    glfwGetFramebufferSize(window, &fb_w, &fb_h);
    glViewport(0, 0, fb_w, fb_h);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    float points[] = {
        -0.5f,
        -0.5f,
        0.5f,
        -0.5f,
        0.5f,
        0.5f,

        // 0.5f, 0.5f,
        -0.5f,
        0.5f,
        // -0.5f, -0.5f
    };

    unsigned int indices[] = {
        0, 1, 2,
        2, 3, 0};

    unsigned int vao;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    unsigned int buffer;
    glGenBuffers(1, &buffer);
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(points), points, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), 0);

    unsigned int ibo;
    glGenBuffers(1, &ibo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    std::string vertexShader = ReadTextFile("shader/triangle.vert");
    std::string fragmentShader = ReadTextFile("shader/triangle.frag");
    if (vertexShader.empty() || fragmentShader.empty())
    {
        glfwTerminate();
        return EXIT_FAILURE;
    }

    unsigned int shader = CreateShader(vertexShader, fragmentShader);
    glUseProgram(shader);

    int location = glGetUniformLocation(shader, "u_Color");
    glUniform4f(location, 0.8f, 0.3f, 0.2f, 1.0f);

    // -------------------------------------------------------------------------
    // Main loop
    // -------------------------------------------------------------------------

    float r = 0.0f;
    float increment = 0.01f;
    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        // int w{}, h{};
        // glfwGetFramebufferSize(window, &w, &h);
        // glViewport(0, 0, w, h);

        glClearColor(0.12f, 0.12f, 0.14f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUniform4f(location, r, 0.3f, 0.2f, 1.0f);

        // glDrawArrays(GL_TRIANGLES, 0, 4);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);

        if (r > 1.0f)
            increment = -0.01f;
        else if (r < 0.0f)
            increment = 0.01f;
        r += increment;

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glDeleteProgram(shader);

    glfwTerminate();
    return EXIT_SUCCESS;
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

void getOpenGLVersionInfo()
{
    const GLubyte *renderer = glGetString(GL_RENDERER);
    const GLubyte *vendor = glGetString(GL_VENDOR);
    const GLubyte *version = glGetString(GL_VERSION);
    const GLubyte *glslVersion = glGetString(GL_SHADING_LANGUAGE_VERSION);

    auto to_cstr = [](const GLubyte *s) -> const char *
    {
        return s ? reinterpret_cast<const char *>(s) : "(unavailable)";
    };

    fmt::print("Renderer: {}\n", to_cstr(renderer));
    fmt::print("Vendor: {}\n", to_cstr(vendor));
    fmt::print("OpenGL Version: {}\n", to_cstr(version));
    fmt::print("GLSL Version: {}\n", to_cstr(glslVersion));
}
