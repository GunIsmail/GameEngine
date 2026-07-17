#include "Application.h"
#include "Render/MeshManager.h"
#include "Config/lightConfig.h"

void Application::MouseCallback(GLFWwindow* window, double xpos, double ypos)
{
    Application* app = (Application*)glfwGetWindowUserPointer(window);

    if (app->firstMouse)
    {
        app->lastX = (float)xpos;
        app->lastY = (float)ypos;
        app->firstMouse = false;
    }

    float xoffset = (float)xpos - app->lastX;
    float yoffset = app->lastY - (float)ypos; // Y ekseni ters cevrilmis (asagi -> yukari)

    app->lastX = (float)xpos;
    app->lastY = (float)ypos;

    app->camera->processMouseMovement(xoffset, yoffset);
}

bool Application::Init()
{
    window = startWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE);
    if (!window)
    {
        return false;
    }

    glEnable(GL_DEPTH_TEST);

    glfwSetWindowUserPointer(window, this);

    //MOUSE-LOOK KODU BU ACIP KAPATILABILIR.
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(window, MouseCallback);

    shader = Shader::FromFiles("assets/shaders/basic.vert", "assets/shaders/basic.frag");
    if (!shader)
    {
        return false; // shader olmadan motor calisamaz
    }
    camera = new Camera(CAMERA_START_POSITION);

    cubeMesh = MeshManager::GetInstance().GetMesh(ShapeType::CUBE);
    groundMesh = MeshManager::GetInstance().GetMesh(ShapeType::GROUND);
    vehicle = new SimpleKinematicVehicle(cubeMesh, glm::vec3(0.0f, 0.5f, 0.0f));
    // GECICI: ObjLoader henuz 6-float formata gecmedi (Asama 4'te acilacak)
     testMesh = MeshManager::GetInstance().LoadMesh("assets/mercedes.obj");


    return true;
}

void Application::Run()
{
    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = (float)glfwGetTime();
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        glfwPollEvents(); // X tusuna basilma kontrolu
        InputHandler::processInput(window, *camera, deltaTime);
        InputHandler::processVehicleInput(window, *vehicle, deltaTime);


        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader->use();

        glm::mat4 view = camera->getViewMatrix();
        glm::mat4 projection = camera->getProjectionMatrix((float)WINDOW_WIDTH / (float)WINDOW_HEIGHT);

        glUniformMatrix4fv(glGetUniformLocation(shader->ID, "view"), 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(shader->ID, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

        // Isik (gunes) uniform'lari - tum nesneler ayni isigi kullanir
        glUniform3fv(glGetUniformLocation(shader->ID, "lightDirection"), 1, glm::value_ptr(LIGHT_DIRECTION));
        glUniform3fv(glGetUniformLocation(shader->ID, "lightColor"), 1, glm::value_ptr(LIGHT_COLOR));
        glUniform1f(glGetUniformLocation(shader->ID, "ambientStrength"), AMBIENT_STRENGTH);

        // Zemin
        glm::mat4 groundModel = glm::mat4(1.0f);
        glUniformMatrix4fv(glGetUniformLocation(shader->ID, "model"), 1, GL_FALSE, glm::value_ptr(groundModel));
        glUniform3fv(glGetUniformLocation(shader->ID, "objectColor"), 1, glm::value_ptr(GROUND_COLOR));
        groundMesh->Draw();

        // Kup (arac siniif)
        const Transform& vt = vehicle->GetTransform();
        glm::mat4 vehicleModel = glm::translate(glm::mat4(1.0f), vt.position);
        vehicleModel = glm::rotate(vehicleModel, glm::radians(vt.rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));

        glUniformMatrix4fv(glGetUniformLocation(shader->ID, "model"), 1, GL_FALSE, glm::value_ptr(vehicleModel));
        glUniform3fv(glGetUniformLocation(shader->ID, "objectColor"), 1, glm::value_ptr(CUBE_COLOR));
        vehicle->GetMesh()->Draw();

        if(testMesh)
        {
            glm::mat4 testModel = glm::translate(glm::mat4(1.0f), glm::vec3(2.0f, 0.5f, 0.0f));
            glUniformMatrix4fv(glGetUniformLocation(shader->ID, "model"), 1, GL_FALSE, glm::value_ptr(testModel));
            glUniform3fv(glGetUniformLocation(shader->ID, "objectColor"), 1, glm::value_ptr(CUBE_COLOR));
            testMesh->Draw();
        }
        



        glfwSwapBuffers(window);
        float frameEnd = (float)glfwGetTime();
        float frameDuration = frameEnd - currentFrame;

    if (frameDuration < TARGET_FRAME_TIME)
    {
    std::this_thread::sleep_for(std::chrono::duration<float>(TARGET_FRAME_TIME - frameDuration));
    }

    }
}
// uygulama kapanmırken kaynakları release et 

void Application::Shutdown()
{
    delete shader;
    delete camera;
    delete vehicle;
    MeshManager::GetInstance().CleanUp();
    destroyWindow(window);
}
