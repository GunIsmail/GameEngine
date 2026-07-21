#pragma once

#include "Core/Window.h"
#include "Core/InputHandler.h"
#include "Config/windowConfig.h"
#include "Config/engineConfig.h"
#include "Render/Shader.h"
#include "Render/Camera.h"
#include "Render/Mesh.h"
#include "Render/Model.h"
#include <glm/gtc/type_ptr.hpp>
#include "Render/Primitives.h"
#include "Config/colorConfig.h"
#include "Vehicle/IVehicle.h"
#include "Vehicle/SimpleKinematicVehicle.h"
#include "Render/LightManager/lightManager.h"


#include <GLFW/glfw3.h>
#include <chrono>
#include <thread>

class Application
{
public:
    bool Init();
    void Run();
    void Shutdown();

private:
    static void MouseCallback(GLFWwindow* window, double xpos, double ypos);

    // pointer uyeler her zaman nullptr ile baslatilir --
    // baslatilmamis pointer cop deger tasir ve if(ptr) kontrolunu yaniltir!
    GLFWwindow* window = nullptr;
    Shader* shader = nullptr;
    Camera* camera = nullptr;
    Mesh* cubeMesh = nullptr;
    Mesh* groundMesh = nullptr;
    Model* testModel = nullptr;
    IVehicle* vehicle = nullptr;
    LightManager lightManager; // duz nesne: new/delete gerektirmez
    float lastFrame = 0.0f;

    //mouse look icin mouse pos tutan declaration 
    float lastX = 0.0f;
    float lastY = 0.0f;
    bool firstMouse = true;
};

