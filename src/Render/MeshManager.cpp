#include "MeshManager.h"
#include "Render/Primitives.h"
#include "Render/ObjectLoader/ObjLoader.h"
#include "Render/ObjectLoader/MtlLoader.h"
#include "Render/ObjectLoader/AssimpLoader.h"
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


// Malzemeli/dokulu model yukleme: OBJ (parcalar) + MTL (renk/doku) birlestirilir.
Model* MeshManager::LoadModel(const std::string& path)
{
    auto cached = m_models.find(path);
    if (cached != m_models.end())
    {
        return cached->second;
    }

    // uzantiya gore dagit: .obj bizim elle yazdigimiz parser, digerleri Assimp
    std::string ext = std::filesystem::path(path).extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    if (ext != ".obj")
    {
        Model* model = LoadModelWithAssimp(path);
        if (model)
        {
            m_models.emplace(path, model);
        }
        return model; // nullptr olabilir
    }

    ObjModel objModel;
    if (!LoadObjModel(path, objModel))
    {
        std::cerr << "Model yuklenemedi: " << path << std::endl;
        return nullptr;
    }

    // texture ve mtl yollari OBJ ile ayni klasore gore cozulur
    std::filesystem::path baseDir = std::filesystem::path(path).parent_path();

    // malzemeleri yukle (yoksa harita bos kalir; parcalar varsayilan renge duser)
    std::unordered_map<std::string, MtlMaterial> materials;
    if (!objModel.mtlLib.empty())
    {
        std::filesystem::path mtlPath = baseDir / objModel.mtlLib;
        LoadMtl(mtlPath.string(), materials); // basarisizsa sessizce gec
    }

    Model* model = new Model();
    for (const ObjSubMesh& sub : objModel.subMeshes)
    {
        Mesh* mesh = new Mesh(sub.vertices.data(), (int)(sub.vertices.size() / 8),
                              sub.indices.data(), (int)sub.indices.size());

        Material mat; // varsayilan gri, dokusuz
        auto mit = materials.find(sub.materialName);
        if (mit != materials.end())
        {
            mat.diffuseColor = mit->second.diffuseColor;
            if (!mit->second.diffuseMap.empty())
            {
                std::filesystem::path texPath = baseDir / mit->second.diffuseMap;
                mat.texture = model->GetOrLoadTexture(texPath.string());
            }
        }
        model->AddPart(mesh, mat);
    }

    m_models.emplace(path, model);
    return model;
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
    // Modelleri temizle (Model kendi mesh'lerini ve dokularini siler)
    for (auto& pair : m_models)
    {
        delete pair.second;
    }
    m_models.clear();
}