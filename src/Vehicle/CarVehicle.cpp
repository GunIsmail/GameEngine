#include "CarVehicle.h"
#include "Config/vehicleConfig.h"
#include <cmath>

CarVehicle::CarVehicle(Mesh* mesh, glm::vec3 startPos)
    : VehicleBase(mesh, startPos, CAR_MASS, CAR_ENGINE_FORCE, CAR_DRAG_COEFF),
      m_turnSpeed(CAR_TURN_SPEED)
{}

// yaw'dan ileri yon - eski araçtaki konvansiyonun aynisi (model yonuyle uyumlu)
glm::vec3 CarVehicle::ForwardFromYaw() const
{
    float yaw = glm::radians(m_transform.rotation.y);
    return glm::vec3(-std::sin(yaw), 0.0f, -std::cos(yaw));
}

void CarVehicle::UpdateControls(float deltaTime)
{
    m_transform.rotation.y += m_steer * m_turnSpeed * deltaTime; // direksiyon
}

void CarVehicle::AccumulateForces(float deltaTime)
{
    glm::vec3 fwd = ForwardFromYaw();
    AddThrust(fwd); // gaz * engineForce * ileri
    AddDrag();      // -dragCoeff * hiz
}

void CarVehicle::ApplyConstraints()
{
    m_transform.position.y = 0.0f; // zemine sabit
    m_velocity.y = 0.0f;
}
