
#include "utils.hpp"
#include <fstream>
#include <sstream>

void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

std::string ReadTextFile(const std::string &path)
{
    std::ifstream in(path, std::ios::in);
    if (!in)
    {
        fmt::print("Failed to open shader file: {}\n", path);
        return {};
    }
    std::stringstream buf;
    buf << in.rdbuf();
    return buf.str();
}