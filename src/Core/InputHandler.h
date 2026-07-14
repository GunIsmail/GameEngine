#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Render/Camera.h"
#include "Vehicle/IVehicle.h"

class InputHandler
{
public:
    static void processInput(GLFWwindow* window, Camera& camera, float deltaTime);
    static void processVehicleInput(GLFWwindow* window, IVehicle& vehicle, float deltaTime);
};

