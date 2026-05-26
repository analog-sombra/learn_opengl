#include "info.hpp"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <fmt/core.h>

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
