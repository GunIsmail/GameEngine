#pragma once
#include <vector>
#include <string>
#include <unordered_map>
#include <glm/glm.hpp>
#include "Render/Mesh.h"
#include "Render/Texture.h"
#include "Render/Shader.h"

// Bir parcanin malzemesi: taban renk + opsiyonel doku.
struct Material
{
    glm::vec3 diffuseColor = glm::vec3(0.8f, 0.8f, 0.8f);
    Texture* texture = nullptr; // nullptr = doku yok, duz renk kullan
};

// Coklu-malzemeli model: her parca bir Mesh + bir Material.
// Mesh'lerin ve Texture'larin sahibidir (yikiminda hepsini siler).
class Model
{
public:
    Model() = default;
    ~Model();
    Model(const Model&) = delete;
    Model& operator=(const Model&) = delete;

    // Parca ekler; mesh'in sahipligi Model'e gecer.
    void AddPart(Mesh* mesh, const Material& material);

    // Doku onbellegi: ayni dosya yolu bir kez yuklenir, sonuc (nullptr dahil)
    // saklanir. Sahiplik Model'dedir.
    Texture* GetOrLoadTexture(const std::string& path);

    // Gomulu (bellekten uretilmis) dokular icin. Onbellekte key varsa (deger
    // nullptr olsa bile) true doner. Yoksa cagiran uretip AdoptTexture ile verir.
    bool TryGetTexture(const std::string& key, Texture*& out) const;
    Texture* AdoptTexture(const std::string& key, Texture* tex); // sahiplik Model'e gecer

    // Her parcayi kendi malzemesiyle cizer (renk/doku uniformlarini ayarlar).
    void Draw(Shader& shader) const;

private:
    struct Part { Mesh* mesh; Material material; };
    std::vector<Part> m_parts;
    std::unordered_map<std::string, Texture*> m_textures; // doku sahipligi burada
};
