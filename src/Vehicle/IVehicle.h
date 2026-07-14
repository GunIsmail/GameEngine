#pragma once 

#include "Render/Mesh.h"
#include "Physics/Transform.h"


enum class VehicleInput
{
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    UP,
    DOWN,
    TURN_LEFT,
    TURN_RIGHT
};


class IVehicle
{
public:
    virtual ~IVehicle() = default;

    virtual void ApplyInput(VehicleInput input, float deltaTime) = 0;
    virtual void Update(float deltaTime) = 0;

    virtual const Transform& GetTransform() const = 0;
    virtual Mesh* GetMesh() const = 0;

};
