#include "InputHandler.h"
#include "Config/inputConfig.h"

void InputHandler::processInput(GLFWwindow* window, Camera& camera, float deltaTime)
{

    bool sprinting = glfwGetKey(window, KEY_SPRINT) == GLFW_PRESS;


    if (glfwGetKey(window, KEY_FORWARD) == GLFW_PRESS)
        camera.processKeyboardInput(CameraMovement::FORWARD, deltaTime, sprinting);
    if (glfwGetKey(window, KEY_BACKWARD) == GLFW_PRESS)
        camera.processKeyboardInput(CameraMovement::BACKWARD, deltaTime, sprinting);
    if (glfwGetKey(window, KEY_LEFT) == GLFW_PRESS)
        camera.processKeyboardInput(CameraMovement::LEFT, deltaTime, sprinting);
    if (glfwGetKey(window, KEY_RIGHT) == GLFW_PRESS)
        camera.processKeyboardInput(CameraMovement::RIGHT, deltaTime, sprinting);
    if (glfwGetKey(window, KEY_UP) == GLFW_PRESS)
        camera.processKeyboardInput(CameraMovement::UP, deltaTime, sprinting);
    if (glfwGetKey(window, KEY_DOWN) == GLFW_PRESS)
        camera.processKeyboardInput(CameraMovement::DOWN, deltaTime, sprinting);
}
