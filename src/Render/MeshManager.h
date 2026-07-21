#pragma once

#include "Render/Mesh.h"
#include "Render/Model.h"
#include <unordered_map>
#include <string>

// Geometri tiplerini tanımlayan enum sınıfı
enum class ShapeType
{
    CUBE,
    GROUND
    // Eklenecek sekil tipleri buraya gelecek.
};

class MeshManager
{
public:
//singleton pattern kullanilacak her yerden tek erisim.

    static MeshManager& GetInstance()
    {
        static MeshManager instance;
        return instance;
    }

    MeshManager(const MeshManager&) = delete;
    MeshManager& operator=(const MeshManager&) = delete;

    // Tek bir fonksiyon tüm standart şekilleri döndürür!
    Mesh* GetMesh(ShapeType type);
    Mesh* LoadMesh(const std::string& path);

    // Malzemeli/dokulu model yukler (OBJ + MTL + texture). path bazli cache.
    Model* LoadModel(const std::string& path);

    // Dışarıdan dosya ile yüklenen 3B modeller (OBJ, FBX vb.) veya özel şekiller için
    Mesh* GetCustomMesh(const std::string& name, float* vertices, int vertexCount);

    void CleanUp();

private:
    MeshManager() = default;
    ~MeshManager() = default;

    // Tüm oluşturulan meshleri tek bir map içerisinde tutuyoruz
    std::unordered_map<ShapeType, Mesh*> m_standardMeshes;
    std::unordered_map<std::string, Mesh*> m_customMeshes;
    std::unordered_map<std::string, Model*> m_models;

    // Şekilleri ilk kez oluştururken çağrılan yardımcı fonksiyon
    Mesh* CreateMeshInternal(ShapeType type);
};
