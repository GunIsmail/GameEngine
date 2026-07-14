#include "SimpleKinematicVehicle.h"

//TODO BURADAKI DEGELRER CONFIGE TASINACAK.
SimpleKinematicVehicle::SimpleKinematicVehicle(Mesh* meshPtr, glm::vec3 startPosition)
{
    mesh = meshPtr;
    transform.position = startPosition;
    speed = 2.5f;  
}

void SimpleKinematicVehicle::ApplyInput(VehicleInput input , float deltaTime)
{
    float velocity = speed* deltaTime;

    //Gelen inputa gore arac hareketi 
    switch(input)
    {
        case VehicleInput::FORWARD:
            transform.position += glm::vec3(0.0f, 0.0f, -1.0f) * velocity;
            break;
        case VehicleInput::BACKWARD:
            transform.position += glm::vec3(0.0f, 0.0f, 1.0f) * velocity;
            break;
        case VehicleInput::LEFT:
            transform.position += glm::vec3(-1.0f, 0.0f, 0.0f) * velocity;
            break;
        case VehicleInput::RIGHT:
            transform.position += glm::vec3(1.0f, 0.0f, 0.0f) * velocity;
            break;
        case VehicleInput::UP:
            transform.position += glm::vec3(0.0f, 1.0f, 0.0f) * velocity;
            break;
        case VehicleInput::DOWN:
            transform.position += glm::vec3(0.0f, -1.0f, 0.0f) * velocity;
            break;
        default:
            break;
    }
}

void SimpleKinematicVehicle::Update(float deltaTime)
    {
        // Fizik motoru ile entegrasyon yapialcak.

    }

 Mesh* SimpleKinematicVehicle::GetMesh() const 
    {
        return mesh;
    }

// Transform asla nullptr olamayacagı icin referans dondurduk.
const Transform& SimpleKinematicVehicle::GetTransform() const
    {
        return transform;
    }