#include "MeshManager.h"
#include "Render/Primitives.h"
#include "Render/ObjectLoader/ObjLoader.h"
#include <vector>
#include <filesystem>
#include <algorithm>
#include <cctype>
#include <iostream>

Mesh* MeshManager::GetMesh(ShapeType type)
{
    // map kontrol et daha once olusturuldu mu olusturulmadi mi olusturulduysa direkt o dondurulur.
    auto it = m_standardMeshes.find(type);
    if(it != m_standardMeshes.end())
    {
        return it->second;
    }
    //eger ilk defa cagiriliyosa mape ekle  , dondur 
    Mesh* newMesh = CreateMeshInternal(type);
    if (newMesh)
    {
        m_standardMeshes[type] = newMesh;
    }
    return newMesh;
}

Mesh* MeshManager::CreateMeshInternal(ShapeType type)
{
    switch (type)
    {
        case ShapeType::CUBE:
            return new Mesh(Primitives::cubeVertices, Primitives::cubeVertexCount);
        case ShapeType::GROUND:
            return new Mesh(Primitives::groundVertices, Primitives::groundVertexCount);
        default:
            std::cerr<<"bilinmeyen sekil tipi"<<std::endl;
            return nullptr;
    }
}
// fbx obj gibi dosyalar yuklenirse buradan islem yapilacak.
Mesh* MeshManager::GetCustomMesh(const std::string& name, float* vertices, int vertexCount)
{
    auto it = m_customMeshes.find(name);
    if (it != m_customMeshes.end())
    {
        return it->second;
    }
    Mesh* newMesh = new Mesh(vertices, vertexCount);
    m_customMeshes[name] = newMesh;
    return newMesh;
}

// mesh dosya yukleme fonksiyonu 
Mesh* MeshManager::LoadMesh(const std::string& path)
{
    
    auto cachedMesh = m_customMeshes.find(path);

    if (cachedMesh != m_customMeshes.end())
    {
        return cachedMesh->second;
    }

    std::filesystem::path filePath(path);

    std::string extension = filePath.extension().string();

    std::transform(
        extension.begin(),
        extension.end(),
        extension.begin(),
        [](unsigned char character)
        {
            return static_cast<char>(std::tolower(character));
        }
    );

    Mesh* newMesh = nullptr;

    if (extension == ".obj")
    {
        std::vector<float> vertices;
        std::vector<unsigned int> indices;
        if (LoadObj(path, vertices, indices))
        {
            // vertex formati 8 float (pozisyon + normal + uv)
            newMesh = new Mesh(vertices.data(), (int)(vertices.size() / 8),
                               indices.data(), (int)indices.size());
        }
    }
    else
    {
        std::cerr
            << "Desteklenmeyen mesh formati: "
            << extension
            << std::endl;

        return nullptr;
    }

    if (newMesh == nullptr)
    {
        std::cerr
            << "Mesh yuklenemedi: "
            << path
            << std::endl;

        return nullptr;
    }

    m_customMeshes.emplace(path, newMesh);

    return newMesh;
}


void MeshManager::CleanUp()
{
    // Standart mesh'leri temizle
    for (auto& pair : m_standardMeshes)
    {
        delete pair.second;
    }
    m_standardMeshes.clear();
    // Özel meshleri temizle
    for (auto& pair : m_customMeshes)
    {
        delete pair.second;
    }
    m_customMeshes.clear();
}