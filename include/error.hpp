#ifndef __ERROR_HPP__
#define __ERROR_HPP__

#include <glad/glad.h>
#include <GLFW/glfw3.h>

// __old error handling code
#define ASSERT(x) \
    if (!(x))     \
        __debugbreak();

#define GLCall(x)   \
    GlClearError(); \
    x;              \
    ASSERT(GlLogCall(#x, __FILE__, __LINE__))

void GlClearError();
bool GlLogCall(const char *function, const char *file, int line);

// __Old error handling code

bool IsOpenGLExtensionSupported(const char *extensionName);

void APIENTRY OpenGLDebugCallback(GLenum source,
                                  GLenum type,
                                  GLuint id,
                                  GLenum severity,
                                  GLsizei length,
                                  const GLchar *message,
                                  const void *userParam);

void SetupOpenGLDebugCallback();
#endif // __ERROR_HPP__