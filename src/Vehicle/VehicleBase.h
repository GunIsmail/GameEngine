#pragma once
#include "IVehicle.h"
#include <glm/glm.hpp>

// Tum araclarin paylastigi fizik makinesi. Newton cekirdegini (F=ma, entegre)
// BIR kez burada tanimlar; araba/ucak sadece "hangi kuvvetler" ve "hangi kisit"

class VehicleBase : public IVehicle
{
public:
    VehicleBase(Mesh* mesh, glm::vec3 startPos,
                float mass, float engineForce, float dragCoeff);

    // ISKELET - final: alt siniflar akisi degistiremez, sadece kancalari doldurur.
    void Update(float deltaTime) override final;

    // Ortak girdi haritalamasi (gaz + donus). Ucak bunu genisletir (pitch/roll).
    void ApplyInput(VehicleInput input, float deltaTime) override;

    const Transform& GetTransform() const override { return m_transform; }
    Mesh* GetMesh() const override { return m_mesh; }

protected:
    // KANCALAR - Update icinden cagrilir:
    virtual void AccumulateForces(float deltaTime) = 0; // araca/ucaga ozel kuvvetler
    virtual void ApplyConstraints() {}                  // varsayilan: kisit yok
    virtual void UpdateControls(float deltaTime) {} // yaw/steer; ucak pitch/roll ekler


    // ORTAK kuvvet ureticileri - hem araba hem ucak cagirir:
    void AddThrust(const glm::vec3& forward) { m_forceAccum += forward * m_throttle * m_engineForce; }
    void AddDrag()                           { m_forceAccum += -m_dragCoeff * m_velocity; }
    void AddForce(const glm::vec3& f)        { m_forceAccum += f; }

    Transform m_transform;
    glm::vec3  m_velocity   {0.0f};
    glm::vec3  m_forceAccum {0.0f};

    float m_mass;
    float m_engineForce;
    float m_dragCoeff;

    // ortak kontrol niyeti (-1..1) - ApplyInput doldurur, kancalar okur
    float m_throttle = 0.0f;
    float m_steer    = 0.0f;

    Mesh* m_mesh;
};
