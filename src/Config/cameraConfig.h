#pragma once

#include <glm/glm.hpp>

const glm::vec3 CAMERA_START_POSITION = glm::vec3(0.0f, 0.0f, 3.0f);
const glm::vec3 CAMERA_WORLD_UP = glm::vec3(0.0f, 1.0f, 0.0f);

const float CAMERA_DEFAULT_YAW = -90.0f;
const float CAMERA_DEFAULT_PITCH = 0.0f;
const float CAMERA_DEFAULT_SPEED = 2.5f;
const float Camera_QUICK_SPEED = 5.0f;
const float CAMERA_DEFAULT_FOV = 45.0f;
const float CAMERA_DEFAULT_SENSITIVITY = 0.1f;

const float CAMERA_PITCH_LIMIT = 89.0f;

const float CAMERA_NEAR_PLANE = 0.1f;
const float CAMERA_FAR_PLANE = 100.0f;
