#pragma once
#include "Config/vehicleConfig.h"
#include "IVehicle.h"

class SimpleKinematicVehicle : public IVehicle
{
public:
    SimpleKinematicVehicle(Mesh* mesh, glm::vec3 startPosition);

    void ApplyInput(VehicleInput input, float deltaTime) override;
    void Update(float deltaTime) override;

    const Transform& GetTransform() const override;
    Mesh* GetMesh() const override;

private:
    Transform transform;
    Mesh* mesh;  
    
    float speed;
    //aracin donus hizi
    float turnSpeed;
};
