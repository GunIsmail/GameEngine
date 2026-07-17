#pragma once
#include <glm/glm.hpp>

// Gunes (directional light) ayarlari.
// Directional light'in konumu yoktur, sadece yonu vardir; tum sahneye paralel vurur.

// Isigin GELDIGI yon (yukaridan, hafif capraz). Normalize edilmis olmali.
inline const glm::vec3 LIGHT_DIRECTION = glm::normalize(glm::vec3(-0.4f, -1.0f, -0.3f));

// Isik rengi (hafif sicak beyaz gunes)
inline const glm::vec3 LIGHT_COLOR = glm::vec3(1.0f, 1.0f, 0.95f);

// Ambient: golgede kalan yuzeylerin simsiyah olmamasi icin taban aydinlik (0-1)
inline const float AMBIENT_STRENGTH = 0.25f;

inline const float SPECULAR_STRENGTH = 0.5f; // parlama siddeti
inline const float SHININESS = 32.0f; // parlama keskinligi