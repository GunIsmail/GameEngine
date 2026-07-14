#pragma once
#include <glad/glad.h>

#include <GLFW/glfw3.h>
#include <iostream>

void framebufferSizeCallback(GLFWwindow* window, int width, int height);


GLFWwindow* startWindow(int width, int height, const char* title);

void destroyWindow(GLFWwindow* window);

void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);

