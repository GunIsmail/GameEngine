#pragma once

class Time
{
public:
    void BeginFrame(); // her frame basi: deltaTime'i gunceller
    void EndFrame();   // her frame sonu: hedef FPS'e gore bekler (sleep)

    float DeltaTime() const { return m_deltaTime; }
    float TotalTime() const { return m_currentFrame; }
    unsigned long FrameCount() const { return m_frameCount; }

private:
    float m_lastFrame = 0.0f;    // onceki frame'in zaman damgasi
    float m_currentFrame = 0.0f; // bu frame'in baslangic zamani
    float m_deltaTime = 0.0f;
    unsigned long m_frameCount = 0;
};
