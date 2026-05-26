
#include "error.hpp"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <fmt/core.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <DbgHelp.h>
#pragma comment(lib, "dbghelp.lib")

static void PrintCallStack()
{
    HANDLE process = GetCurrentProcess();
    SymInitialize(process, nullptr, TRUE);

    void *stack[32];
    // Skip 2 frames: PrintCallStack itself + OpenGLDebugCallback
    USHORT frames = CaptureStackBackTrace(2, 32, stack, nullptr);

    SYMBOL_INFO *symbol = static_cast<SYMBOL_INFO *>(calloc(sizeof(SYMBOL_INFO) + 256 * sizeof(char), 1));
    symbol->MaxNameLen = 255;
    symbol->SizeOfStruct = sizeof(SYMBOL_INFO);

    IMAGEHLP_LINE64 line = {};
    line.SizeOfStruct = sizeof(IMAGEHLP_LINE64);

    fmt::print("  Call stack:\n");
    for (USHORT i = 0; i < frames; ++i)
    {
        SymFromAddr(process, reinterpret_cast<DWORD64>(stack[i]), nullptr, symbol);
        DWORD displacement = 0;
        if (SymGetLineFromAddr64(process, reinterpret_cast<DWORD64>(stack[i]), &displacement, &line))
            fmt::print("[{}] {} ({}:{})\n", i, symbol->Name, line.FileName, line.LineNumber);
        else
            fmt::print("[{}] {} (0x{:x})\n", i, symbol->Name, symbol->Address);
    }

    free(symbol);
}
#endif

void GlClearError()
{
    while (glGetError() != GL_NO_ERROR)
        ;
}

bool GlLogCall(const char *function, const char *file, int line)
{
    while (GLenum error = glGetError())
    {
        fmt::print("{}:{}: OpenGL error {} in function {}\n", file, line, error, function);
        return false;
    }
    return true;
}

bool IsOpenGLExtensionSupported(const char *extensionName)
{
    GLint extensionCount = 0;
    glGetIntegerv(GL_NUM_EXTENSIONS, &extensionCount);
    for (GLint i = 0; i < extensionCount; ++i)
    {
        const char *name = reinterpret_cast<const char *>(glGetStringi(GL_EXTENSIONS, static_cast<GLuint>(i)));
        if (name && std::string(name) == extensionName)
            return true;
    }
    return false;
}

void APIENTRY OpenGLDebugCallback(GLenum source,
                                  GLenum type,
                                  GLuint id,
                                  GLenum severity,
                                  GLsizei length,
                                  const GLchar *message,
                                  const void *userParam)
{
    // (void)source;
    (void)length;
    (void)userParam;

    if (type != GL_DEBUG_TYPE_ERROR)
        return;

    fmt::print("OpenGL ERROR id={} severity={} message={} source={}\n", id, severity, message ? message : "(null)", source);
#ifdef _WIN32
    PrintCallStack();
#endif
    __debugbreak();
}

void SetupOpenGLDebugCallback()
{
    if (glDebugMessageCallback == nullptr || glDebugMessageControl == nullptr)
    {
        fmt::print("OpenGL debug output is not available: debug callback entry points were not loaded.\n");
        return;
    }

    GLint major = 0;
    GLint minor = 0;
    glGetIntegerv(GL_MAJOR_VERSION, &major);
    glGetIntegerv(GL_MINOR_VERSION, &minor);

    const bool supportsCoreDebug = (major > 4) || (major == 4 && minor >= 3);
    const bool supportsKhrDebug = IsOpenGLExtensionSupported("GL_KHR_debug");
    if (!supportsCoreDebug && !supportsKhrDebug)
    {
        fmt::print("OpenGL debug output is not supported by this runtime context (OpenGL {}.{}, GL_KHR_debug missing).\n", major, minor);
        return;
    }

    int contextFlags = 0;
    glGetIntegerv(GL_CONTEXT_FLAGS, &contextFlags);
    if ((contextFlags & GL_CONTEXT_FLAG_DEBUG_BIT) == 0)
    {
        fmt::print("OpenGL debug context flag is not set; trying to enable debug output anyway.\n");
    }

    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(OpenGLDebugCallback, nullptr);

    // Report only errors to avoid noisy notifications.
    glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_FALSE);
    glDebugMessageControl(GL_DONT_CARE, GL_DEBUG_TYPE_ERROR, GL_DONT_CARE, 0, nullptr, GL_TRUE);
}
