#include "Time.h"
#include <GLFW/glfw3.h>
#include <thread>
#include "Config/engineConfig.h"



void Time::BeginFrame()
{
    m_currentFrame = (float)glfwGetTime();
    m_deltaTime = m_currentFrame - m_lastFrame;
    m_lastFrame = m_currentFrame;
    m_frameCount++;
}

void Time::EndFrame()
{
    float frameDuration = (float)glfwGetTime() - m_currentFrame;

    if (frameDuration < TARGET_FRAME_TIME)
    {
        std::this_thread::sleep_for(std::chrono::duration<float>(TARGET_FRAME_TIME - frameDuration));
    }
}