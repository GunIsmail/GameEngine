#include "lightManager.h"
#include "Config/lightConfig.h"
#include <glm/gtc/type_ptr.hpp>

// config = baslangic degeri, uyeler = canli durum.
// Gun dongusu gibi ozellikler geldiginde uyeler frame frame degisecek,
// config dosyasina dokunulmayacak.
LightManager::LightManager()
    : m_direction(LIGHT_DIRECTION),
      m_color(LIGHT_COLOR),
      m_ambientStrength(AMBIENT_STRENGTH),
      m_specularStrength(SPECULAR_STRENGTH),
      m_shininess(SHININESS)
{
}

void LightManager::Apply(Shader& shader, const glm::vec3& cameraPosition)
{
    glUniform3fv(glGetUniformLocation(shader.ID, "lightDirection"), 1, glm::value_ptr(m_direction));
    glUniform3fv(glGetUniformLocation(shader.ID, "lightColor"), 1, glm::value_ptr(m_color));
    glUniform1f(glGetUniformLocation(shader.ID, "ambientStrength"), m_ambientStrength);

    glUniform3fv(glGetUniformLocation(shader.ID, "viewPos"), 1, glm::value_ptr(cameraPosition));
    glUniform1f(glGetUniformLocation(shader.ID, "specularStrength"), m_specularStrength);
    glUniform1f(glGetUniformLocation(shader.ID, "shininess"), m_shininess);
}
