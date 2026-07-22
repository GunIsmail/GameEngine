#include "VehicleBase.h"

VehicleBase::VehicleBase(Mesh* mesh, glm::vec3 startPos,float mass, float engineForce, float dragCoeff)
:   
    m_mesh(mesh),
    m_mass(mass),
    m_engineForce(engineForce),
    m_dragCoeff(dragCoeff)
{
    m_transform.position = startPos;
}


void VehicleBase::Update(float deltaTime)
{

    UpdateControls(deltaTime);           // 0. KANCA: yonelim (steer -> yaw)
    m_forceAccum = glm::vec3(0.0f);      // 1. torbayi bosalt
    AccumulateForces(deltaTime);         // 2. KANCA: araca ozel kuvvetler eklenir
    glm::vec3 accel = m_forceAccum / m_mass;  // 3. a = F / m
    m_velocity += accel * deltaTime;          //    hiz entegre
    m_transform.position += m_velocity * deltaTime; // pozisyon entegre
    ApplyConstraints();                  // 4. KANCA: araba yerde kal vb.

    // Girdi niyeti bu frame icin tuketildi -> sifirla.
    // (Gecici: InputHandler tus birakilinca cagirmiyor; InputManager gelince degisecek)
    m_throttle = 0.0f;
    m_steer    = 0.0f;
}

void VehicleBase::ApplyInput(VehicleInput input, float deltaTime)
{
    switch (input)
    {
        case VehicleInput::FORWARD:    m_throttle =  1.0f; break;
        case VehicleInput::BACKWARD:   m_throttle = -1.0f; break;
        case VehicleInput::TURN_LEFT:  m_steer    =  1.0f; break;
        case VehicleInput::TURN_RIGHT: m_steer    = -1.0f; break;
        default: break; // LEFT/RIGHT/UP/DOWN: base kullanmaz, ucak override edecek
    }
}