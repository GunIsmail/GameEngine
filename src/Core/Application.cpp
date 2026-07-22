#include "Application.h"
#include "Render/MeshManager.h"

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
    vehicle = new CarVehicle(cubeMesh, glm::vec3(0.0f, 0.5f, 0.0f));
    testModel = MeshManager::GetInstance().LoadModel("assets/su24/su-24.fbx");


    return true;
}

void Application::Run()
{
    while (!glfwWindowShouldClose(window))
    {
        time.BeginFrame();
       

        glfwPollEvents(); // X tusuna basilma kontrolu
        InputHandler::processInput(window, *camera, time.DeltaTime());
        InputHandler::processVehicleInput(window, *vehicle, time.DeltaTime());
        vehicle->Update(time.DeltaTime()); // fizik entegrasyonu - cizimden ONCE


        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader->use();

        glm::mat4 view = camera->getViewMatrix();
        glm::mat4 projection = camera->getProjectionMatrix((float)WINDOW_WIDTH / (float)WINDOW_HEIGHT);

        glUniformMatrix4fv(glGetUniformLocation(shader->ID, "view"), 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(shader->ID, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

        lightManager.Apply(*shader, camera->position);

        // duz renkli cizimler dokusuz -> onceki frame'de model dokuyu 1 birakmis
        // olabilir, her frame basi sifirla (aksi halde zemin/kup dokulu gorunur)
        glUniform1i(glGetUniformLocation(shader->ID, "useTexture"), 0);


        // Zemin
        glm::mat4 groundModel = glm::mat4(1.0f);
        glUniformMatrix4fv(glGetUniformLocation(shader->ID, "model"), 1, GL_FALSE, glm::value_ptr(groundModel));
        glUniform3fv(glGetUniformLocation(shader->ID, "objectColor"), 1, glm::value_ptr(GROUND_COLOR));
        groundMesh->Draw();

        // Arac = fizik govdesi; gorseli araba Model'i, aracin transform'unda cizilir
        const Transform& vt = vehicle->GetTransform();
        float facingOffset = 90.0f; // modelin burnunu forward'a hizala: 0/90/180/270 dene
        glm::mat4 vehicleModel = glm::translate(glm::mat4(1.0f), vt.position);
        vehicleModel = glm::rotate(vehicleModel, glm::radians(vt.rotation.y + facingOffset), glm::vec3(0.0f, 1.0f, 0.0f));
        glUniformMatrix4fv(glGetUniformLocation(shader->ID, "model"), 1, GL_FALSE, glm::value_ptr(vehicleModel));
        if (testModel)
            testModel->Draw(*shader);

     
        
        glfwSwapBuffers(window);
        time.EndFrame();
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
