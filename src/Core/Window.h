#pragma once

#include <GLFW/glfw3.h>
#include <iostream>



GLFWwindow* startWindow(int width, int height, const char* title);

void destroyWindow(GLFWwindow* window);

void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);

