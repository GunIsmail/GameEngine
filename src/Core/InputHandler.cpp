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

void InputHandler::processVehicleInput(GLFWwindow* window, IVehicle& vehicle, float deltaTime)
{
    if (glfwGetKey(window, VEHICLE_KEY_FORWARD) == GLFW_PRESS)
        vehicle.ApplyInput(VehicleInput::FORWARD, deltaTime);
    if (glfwGetKey(window, VEHICLE_KEY_BACKWARD) == GLFW_PRESS)
        vehicle.ApplyInput(VehicleInput::BACKWARD, deltaTime);
    if (glfwGetKey(window, VEHICLE_KEY_LEFT) == GLFW_PRESS)
        vehicle.ApplyInput(VehicleInput::LEFT, deltaTime);
    if (glfwGetKey(window, VEHICLE_KEY_RIGHT) == GLFW_PRESS)
        vehicle.ApplyInput(VehicleInput::RIGHT, deltaTime);
    if (glfwGetKey(window, VEHICLE_KEY_UP) == GLFW_PRESS)
        vehicle.ApplyInput(VehicleInput::UP, deltaTime);
    if (glfwGetKey(window, VEHICLE_KEY_DOWN) == GLFW_PRESS)
        vehicle.ApplyInput(VehicleInput::DOWN, deltaTime);
        ///////////////////////////////////////////////////////
//donusle ilgili kontrol tuslari K-L tuslari ile saglanacak.
        ///////////////////////////////////////////////////////
    if (glfwGetKey(window, VEHICLE_KEY_TURN_LEFT) == GLFW_PRESS)
        vehicle.ApplyInput(VehicleInput::TURN_LEFT, deltaTime);
    if (glfwGetKey(window, VEHICLE_KEY_TURN_RIGHT) == GLFW_PRESS)
        vehicle.ApplyInput(VehicleInput::TURN_RIGHT, deltaTime);
}
