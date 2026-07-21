#pragma once
#include <string>
#include <unordered_map>
#include <glm/glm.hpp>

// Bir .mtl dosyasindaki tek malzeme.
struct MtlMaterial
{
    glm::vec3 diffuseColor = glm::vec3(0.8f, 0.8f, 0.8f); // Kd - taban renk
    std::string diffuseMap;                               // map_Kd - doku dosyasi (bos = yok)
};

// .mtl dosyasini okur: malzeme adi -> MtlMaterial.
// Bizi ilgilendiren satirlar:
//   newmtl <ad>      -> yeni malzeme blogu baslar
//   Kd <r> <g> <b>   -> diffuse (taban) renk
//   map_Kd <dosya>   -> diffuse doku dosyasi
// Basarisizsa (dosya yok) false doner; out bos kalir.
bool LoadMtl(const std::string& path, std::unordered_map<std::string, MtlMaterial>& out);
