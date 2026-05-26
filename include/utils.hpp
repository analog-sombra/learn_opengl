#ifndef __UTILS_HPP__
#define __UTILS_HPP__

// Include GLAD before GLFW
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <fmt/core.h>
#include <string>

void framebuffer_size_callback(GLFWwindow *window, int width, int height);

void processInput(GLFWwindow *window);

std::string ReadTextFile(const std::string &path);

#endif // __UTILS_HPP__