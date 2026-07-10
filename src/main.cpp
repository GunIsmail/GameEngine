#include <iostream>
#include "Core/Window.h"
#include "Config/windowConfig.h"

int main() {

    GLFWwindow* window = startWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE);
    if (!window)
    {
        return -1;
    }

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();
    }

    destroyWindow(window);

    return 0;
}
