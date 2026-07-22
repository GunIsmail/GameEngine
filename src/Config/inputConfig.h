#pragma once

#include <GLFW/glfw3.h>

const int KEY_FORWARD = GLFW_KEY_W;
const int KEY_BACKWARD = GLFW_KEY_S;
const int KEY_LEFT = GLFW_KEY_A;
const int KEY_RIGHT = GLFW_KEY_D;
const int KEY_UP = GLFW_KEY_E;
const int KEY_DOWN = GLFW_KEY_Q;
const int KEY_SPRINT = GLFW_KEY_LEFT_SHIFT;

const int KEY_QUIT = GLFW_KEY_X;

// Arac kontrolu (ok tuslari - kameradan ayri, cakisma olmasin)
const int VEHICLE_KEY_FORWARD  = GLFW_KEY_UP;     // gaz (burun yonune)
const int VEHICLE_KEY_BACKWARD = GLFW_KEY_DOWN;   // geri
const int VEHICLE_KEY_TURN_LEFT  = GLFW_KEY_LEFT;  // direksiyon sol
const int VEHICLE_KEY_TURN_RIGHT = GLFW_KEY_RIGHT; // direksiyon sag

// ucak icin irtifa (araba yok sayar)
const int VEHICLE_KEY_UP = GLFW_KEY_PAGE_UP;
const int VEHICLE_KEY_DOWN = GLFW_KEY_PAGE_DOWN;

