
#pragma once 
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Config/cameraConfig.h"

enum class CameraMovement
{
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    UP,
    DOWN
};



class Camera
{
    public:
        Camera(glm::vec3 position);

        glm::mat4 getViewMatrix();
        glm::mat4 getProjectionMatrix(float aspectRatio);
        void processKeyboardInput(CameraMovement direction, float deltaTime,bool isSprinting);
        void processMouseMovement(float xoffset, float yoffset);

        glm::vec3 position;
        glm::vec3 front;
        glm::vec3 up;

        float yaw;
        float pitch;
        float speed;
        float shiftSpeed;
        float fov;
        float sensitivity;

    private:
        void updateCameraVectors();

};
