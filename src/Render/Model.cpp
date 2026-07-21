#include "Model.h"
#include <glm/gtc/type_ptr.hpp>

Model::~Model()
{
    for (auto& part : m_parts)
    {
        delete part.mesh;
    }
    for (auto& pair : m_textures)
    {
        delete pair.second; // nullptr silmek guvenli
    }
}

void Model::AddPart(Mesh* mesh, const Material& material)
{
    m_parts.push_back({ mesh, material });
}

Texture* Model::GetOrLoadTexture(const std::string& path)
{
    auto it = m_textures.find(path);
    if (it != m_textures.end())
    {
        return it->second; // daha once denendi (basarili ya da nullptr)
    }
    Texture* tex = Texture::FromFile(path);
    m_textures[path] = tex; // nullptr'i de sakla ki tekrar tekrar denemesin
    return tex;
}

bool Model::TryGetTexture(const std::string& key, Texture*& out) const
{
    auto it = m_textures.find(key);
    if (it == m_textures.end()) return false;
    out = it->second;
    return true;
}

Texture* Model::AdoptTexture(const std::string& key, Texture* tex)
{
    m_textures[key] = tex; // sahiplik Model'e gecti (yikimda silinecek)
    return tex;
}

void Model::Draw(Shader& shader) const
{
    GLint colorLoc   = glGetUniformLocation(shader.ID, "objectColor");
    GLint useTexLoc  = glGetUniformLocation(shader.ID, "useTexture");
    GLint samplerLoc = glGetUniformLocation(shader.ID, "diffuseTexture");

    for (const auto& part : m_parts)
    {
        glUniform3fv(colorLoc, 1, glm::value_ptr(part.material.diffuseColor));

        if (part.material.texture != nullptr)
        {
            glUniform1i(useTexLoc, 1);
            part.material.texture->Bind(0);
            glUniform1i(samplerLoc, 0); // sampler texture unit 0'i okusun
        }
        else
        {
            glUniform1i(useTexLoc, 0); // doku yok -> shader duz renge duser
        }

        part.mesh->Draw();
    }
}
