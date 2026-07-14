#include "SimpleKinematicVehicle.h"

//TODO BURADAKI DEGELRER CONFIGE TASINACAK.
SimpleKinematicVehicle::SimpleKinematicVehicle(Mesh* meshPtr, glm::vec3 startPosition)
{
    mesh = meshPtr;
    transform.position = startPosition;
    speed = VEHICLE_DEFAULT_SPEED;
    turnSpeed = VEHICLE_TURN_SPEED;
}

void SimpleKinematicVehicle::ApplyInput(VehicleInput input , float deltaTime)
{
    float velocity = speed* deltaTime;

    //Gelen inputa gore arac hareketi 
    switch(input)
    {
        case VehicleInput::FORWARD:
        {
            float yawRad = glm::radians(transform.rotation.y);
            glm::vec3 forward = glm::vec3(-sin(yawRad), 0.0f, -cos(yawRad));
            transform.position += forward * velocity;
            break;
        }
        case VehicleInput::BACKWARD:
        {
            float yawRad = glm::radians(transform.rotation.y);
            glm::vec3 forward = glm::vec3(-sin(yawRad), 0.0f, -cos(yawRad));
            transform.position -= forward * velocity;
            break;
        }
        case VehicleInput::LEFT:
        {
            float yawRad = glm::radians(transform.rotation.y);
            glm::vec3 right = glm::vec3(cos(yawRad), 0.0f, -sin(yawRad));
            transform.position -= right * velocity;
            break;
        }
        case VehicleInput::RIGHT:
        {
            float yawRad = glm::radians(transform.rotation.y);
            glm::vec3 right = glm::vec3(cos(yawRad), 0.0f, -sin(yawRad));
            transform.position += right * velocity;
            break;
        }
        case VehicleInput::UP:
            transform.position += glm::vec3(0.0f, 1.0f, 0.0f) * velocity;
            break;
        case VehicleInput::DOWN:
            transform.position += glm::vec3(0.0f, -1.0f, 0.0f) * velocity;
            break;
        case VehicleInput::TURN_LEFT:
            transform.rotation.y += turnSpeed * deltaTime;
            break;
        case VehicleInput::TURN_RIGHT:
            transform.rotation.y -= turnSpeed * deltaTime;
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