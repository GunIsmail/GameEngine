#pragma once
#include <glm/glm.hpp>
#include "Render/Shader.h"

// Sahnenin isik durumunu tutar ve her frame shader'a uygular.
// Baslangic degerleri lightConfig.h'den gelir; calisma zamaninda
// degistirilebilir (ileride gun dongusu vb. icin).
class LightManager
{
public:
    LightManager();

    // Isik uniform'larini verilen shader'a gonderir.
    // cameraPosition specular hesabi icin gerekli (viewPos).
    // Shader'in zaten use() edilmis olmasi beklenir.
    void Apply(Shader& shader, const glm::vec3& cameraPosition);

private:
    glm::vec3 m_direction;      // isigin geldigi yon (normalize)
    glm::vec3 m_color;
    float m_ambientStrength;
    float m_specularStrength;
    float m_shininess;
};
