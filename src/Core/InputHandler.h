#pragma once
#include <GLFW/glfw3.h>
#include "Render/Camera.h"

class InputHandler
{
public:
    static void processInput(GLFWwindow* window, Camera& camera, float deltaTime);
};
