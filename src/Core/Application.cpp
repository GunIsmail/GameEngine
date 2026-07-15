#include "Application.h"
#include "Render/MeshManager.h"



namespace
{
    const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}
)";

    const char* fragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;
uniform vec3 objectColor;

void main()
{
    FragColor = vec4(objectColor, 1.0);
}
)";
}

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

    shader = new Shader(vertexShaderSource, fragmentShaderSource);
    camera = new Camera(CAMERA_START_POSITION);

    cubeMesh = MeshManager::GetInstance().GetMesh(ShapeType::CUBE);
    groundMesh = MeshManager::GetInstance().GetMesh(ShapeType::GROUND);
    vehicle = new SimpleKinematicVehicle(cubeMesh, glm::vec3(0.0f, 0.5f, 0.0f));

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

        // 2. Kup (Sabit duran baska bir kup)
        glm::mat4 secondCubeModel = glm::translate(glm::mat4(1.0f), glm::vec3(3.0f, 0.5f, -2.0f)); // Farklı bir pozisyon (X=3, Y=0.5, Z=-2)
        // Dilersen biraz döndürebilirsin de:
        // secondCubeModel = glm::rotate(secondCubeModel, glm::radians(45.0f), glm::vec3(0.0f, 1.0f, 0.0f));

        glUniformMatrix4fv(glGetUniformLocation(shader->ID, "model"), 1, GL_FALSE, glm::value_ptr(secondCubeModel));
        glUniform3fv(glGetUniformLocation(shader->ID, "objectColor"), 1, glm::value_ptr(glm::vec3(0.2f, 0.7f, 0.3f))); // Yeşil renk
        cubeMesh->Draw(); // Aynı cubeMesh referansını kullanıyoruz!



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
