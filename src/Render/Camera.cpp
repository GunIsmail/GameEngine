
#include "Camera.h"

Camera::Camera(glm::vec3 startPosition)
{
    position = startPosition;
    up = CAMERA_WORLD_UP;
    yaw = CAMERA_DEFAULT_YAW;
    pitch = CAMERA_DEFAULT_PITCH;
    speed = CAMERA_DEFAULT_SPEED;
    shiftSpeed= Camera_QUICK_SPEED;
    fov = CAMERA_DEFAULT_FOV;
    sensitivity = CAMERA_DEFAULT_SENSITIVITY;

    updateCameraVectors();
}

glm::mat4 Camera::getViewMatrix()
{
    return glm::lookAt(position, position + front, up);
}

glm::mat4 Camera::getProjectionMatrix(float aspectRatio)
{
    return glm::perspective(glm::radians(fov), aspectRatio, CAMERA_NEAR_PLANE, CAMERA_FAR_PLANE);
}

void Camera::processKeyboardInput(CameraMovement direction, float deltaTime,bool isSprinting)
{
    if(isSprinting)
    {
        speed= shiftSpeed;
    }
     else
     {
        speed= CAMERA_DEFAULT_SPEED;
     }
    
    
    float velocity = speed * deltaTime;

    if (direction == CameraMovement::FORWARD)
        position += front * velocity;
    if (direction == CameraMovement::BACKWARD)
        position -= front * velocity;
    if (direction == CameraMovement::LEFT)
        position -= glm::normalize(glm::cross(front, up)) * velocity;
    if (direction == CameraMovement::RIGHT)
        position += glm::normalize(glm::cross(front, up)) * velocity;
    if (direction == CameraMovement::UP)
        position += CAMERA_WORLD_UP * velocity;
    if (direction == CameraMovement::DOWN)
        position -= CAMERA_WORLD_UP * velocity;
}

void Camera::processMouseMovement(float xoffset, float yoffset)
{
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    if (pitch > CAMERA_PITCH_LIMIT)
        pitch = CAMERA_PITCH_LIMIT;
    if (pitch < -CAMERA_PITCH_LIMIT)
        pitch = -CAMERA_PITCH_LIMIT;

    updateCameraVectors();
}

void Camera::updateCameraVectors()
{
    glm::vec3 newFront;
    newFront.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    newFront.y = sin(glm::radians(pitch));
    newFront.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    front = glm::normalize(newFront);
}
