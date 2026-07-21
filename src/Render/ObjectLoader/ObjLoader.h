// ObjLoader.h
#pragma once
#include <string>
#include <vector>

// --- Basit tek-mesh yukleme (malzeme yok) ---
// Tum geometriyi tek vertex/index listesine toplar. 8 float/vertex.
bool LoadObj(const std::string& path,
             std::vector<float>& outVertices,
             std::vector<unsigned int>& outIndices);

// --- Malzemeli model yukleme ---
// Model, malzemeye (usemtl) gore alt parcalara (submesh) bolunur; her parca
// kendi vertex/index listesini ve ait oldugu malzeme adini tasir.
struct ObjSubMesh
{
    std::vector<float> vertices;        // 8 float/vertex (poz + normal + uv)
    std::vector<unsigned int> indices;
    std::string materialName;           // "" = malzemesiz
};

struct ObjModel
{
    std::vector<ObjSubMesh> subMeshes;
    std::string mtlLib;                 // mtllib satirindaki .mtl dosya adi ("" = yok)
};

// OBJ'yi malzeme gruplarina bolerek yukler. Basarisizsa false.
bool LoadObjModel(const std::string& path, ObjModel& out);
