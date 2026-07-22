#pragma once
#include "VehicleBase.h"

class CarVehicle : public VehicleBase
{
public:
    CarVehicle(Mesh* mesh, glm::vec3 startPos);

protected:
    void UpdateControls(float deltaTime) override;   // direksiyon -> yaw
    void AccumulateForces(float deltaTime) override; // motor + drag
    void ApplyConstraints() override;                // yerde kal

private:
    float m_turnSpeed;
    glm::vec3 ForwardFromYaw() const; // yaw'dan ileri vektoru (araba-ozel yonelim)
};
