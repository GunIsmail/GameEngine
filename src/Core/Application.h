#pragma once

#include "Core/Window.h"
#include "Core/InputHandler.h"
#include "Config/windowConfig.h"
#include "Render/Shader.h"
#include "Render/Camera.h"
#include "Render/Mesh.h"
#include <glm/gtc/type_ptr.hpp>


class Application
{
public:
    bool Init();
    void Run();
    void Shutdown();

private:
    static void MouseCallback(GLFWwindow* window, double xpos, double ypos);

    GLFWwindow* window;
    Shader* shader;
    Camera* camera;
    Mesh* cubeMesh;
    Mesh* groundMesh;
    float lastFrame = 0.0f;

    float lastX = 0.0f;
    float lastY = 0.0f;
    bool firstMouse = true;
};
