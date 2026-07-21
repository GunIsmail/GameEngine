#include "AssimpLoader.h"
#include "Render/Model.h"
#include "Render/Mesh.h"
#include "Render/Texture.h"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <filesystem>
#include <iostream>
#include <vector>
#include <algorithm>

namespace
{
    // Modelleri sahnede makul boyuta getirmek icin hedef: en buyuk boyut ~ bu kadar birim.
    // FBX'ler cogu zaman cm/mm birimli (100x buyuk) ve orijin disinda gelir; normalize
    // etmezsek arac ekranin disinda/devasa kalir. Zemin ~20 birim, kup 1 birim.
    constexpr float NORMALIZE_TARGET_SIZE = 4.0f;

    glm::vec3 ToGlm(const aiColor3D& c) { return glm::vec3(c.r, c.g, c.b); }

    // Tum sahnenin sinir kutusunu (dugum donusumleri bakilmis dunya uzayinda) hesaplar.
    void ComputeBounds(const aiNode* node, const aiScene* s, const aiMatrix4x4& parent,
                       aiVector3D& mn, aiVector3D& mx)
    {
        aiMatrix4x4 world = parent * node->mTransformation;
        for (unsigned i = 0; i < node->mNumMeshes; i++)
        {
            const aiMesh* m = s->mMeshes[node->mMeshes[i]];
            for (unsigned v = 0; v < m->mNumVertices; v++)
            {
                aiVector3D p = world * m->mVertices[v];
                mn.x = std::min(mn.x, p.x); mn.y = std::min(mn.y, p.y); mn.z = std::min(mn.z, p.z);
                mx.x = std::max(mx.x, p.x); mx.y = std::max(mx.y, p.y); mx.z = std::max(mx.z, p.z);
            }
        }
        for (unsigned i = 0; i < node->mNumChildren; i++)
            ComputeBounds(node->mChildren[i], s, world, mn, mx);
    }

    // Bir aiMesh'i, dunya donusumu + normalize (offset cikar, scale uygula) ile
    // 8-float vertex + index'e cevirir. offset = modeli orijine tasir, scale = boyut.
    Mesh* BuildMesh(const aiMesh* m, const aiMatrix4x4& world,
                    const aiVector3D& offset, float scale)
    {
        aiMatrix3x3 normalMat(world); // dogrusal kisim (translation'siz) - normaller icin

        std::vector<float> verts;
        verts.reserve(m->mNumVertices * 8);
        for (unsigned i = 0; i < m->mNumVertices; i++)
        {
            aiVector3D p = world * m->mVertices[i];
            p = (p - offset) * scale; // orijine ortala + zemine oturt + olcekle
            aiVector3D n = m->HasNormals() ? (normalMat * m->mNormals[i]) : aiVector3D(0, 1, 0);
            n.Normalize(); // uniform scale + translation normali dondurmez, yon korunur
            float u = 0.0f, v = 0.0f;
            if (m->HasTextureCoords(0))
            {
                u = m->mTextureCoords[0][i].x;
                v = m->mTextureCoords[0][i].y;
            }
            verts.push_back(p.x); verts.push_back(p.y); verts.push_back(p.z);
            verts.push_back(n.x); verts.push_back(n.y); verts.push_back(n.z);
            verts.push_back(u);   verts.push_back(v);
        }

        std::vector<unsigned int> idx;
        idx.reserve(m->mNumFaces * 3);
        for (unsigned f = 0; f < m->mNumFaces; f++)
        {
            const aiFace& face = m->mFaces[f];
            for (unsigned j = 0; j < face.mNumIndices; j++)
                idx.push_back(face.mIndices[j]);
        }

        return new Mesh(verts.data(), (int)(verts.size() / 8), idx.data(), (int)idx.size());
    }

    // Gomulu dokuyu (bellekteki) Texture'a cevirir; onbelleklenir, sahiplik Model'de.
    Texture* LoadEmbedded(const aiTexture* emb, const std::string& key, Model* model)
    {
        Texture* cached;
        if (model->TryGetTexture(key, cached)) return cached;

        Texture* t = nullptr;
        if (emb->mHeight == 0)
        {
            // sikistirilmis blob (png/jpg) - mWidth blob'un bayt uzunlugudur
            t = Texture::FromMemory(reinterpret_cast<const unsigned char*>(emb->pcData),
                                    (int)emb->mWidth);
        }
        else
        {
            // ham pikseller: aiTexel BGRA sirali -> RGBA'ya cevir
            int w = (int)emb->mWidth, h = (int)emb->mHeight;
            std::vector<unsigned char> rgba((size_t)w * h * 4);
            for (int i = 0; i < w * h; i++)
            {
                rgba[i * 4 + 0] = emb->pcData[i].r;
                rgba[i * 4 + 1] = emb->pcData[i].g;
                rgba[i * 4 + 2] = emb->pcData[i].b;
                rgba[i * 4 + 3] = emb->pcData[i].a;
            }
            t = Texture::FromRawPixels(rgba.data(), w, h, 4);
        }
        return model->AdoptTexture(key, t);
    }

    // Bir aiMaterial'dan renk + doku (harici dosya ya da gomulu) cozer.
    Material BuildMaterial(const aiScene* scene, const aiMaterial* aimat,
                           const std::filesystem::path& baseDir, Model* model)
    {
        Material mat;

        aiColor3D diff(0.8f, 0.8f, 0.8f);
        if (aimat->Get(AI_MATKEY_COLOR_DIFFUSE, diff) == AI_SUCCESS)
            mat.diffuseColor = ToGlm(diff);

        aiString texPath;
        if (aimat->GetTexture(aiTextureType_DIFFUSE, 0, &texPath) == AI_SUCCESS)
        {
            std::string tp = texPath.C_Str();

            // gomulu doku? Assimp bunu "*0" gibi verir; GetEmbeddedTexture cozer
            const aiTexture* emb = scene->GetEmbeddedTexture(tp.c_str());
            if (emb)
            {
                mat.texture = LoadEmbedded(emb, "embedded:" + tp, model);
            }
            else
            {
                // harici dosya: FBX bazen mutlak / ters-slash yol verir.
                // Once oldugu gibi dene, bulunamazsa sadece dosya adiyla baseDir'de ara.
                std::filesystem::path p(tp);
                std::filesystem::path full = baseDir / p.filename();
                mat.texture = model->GetOrLoadTexture(full.string());
            }
        }

        return mat;
    }

    // Dugum agacini gezerek her mesh icin bir parca ekler; donusumleri biriktirir.
    void ProcessNode(const aiNode* node, const aiScene* scene, const aiMatrix4x4& parent,
                     Model* model, const std::vector<Material>& matCache,
                     const aiVector3D& offset, float scale)
    {
        aiMatrix4x4 world = parent * node->mTransformation;

        for (unsigned i = 0; i < node->mNumMeshes; i++)
        {
            const aiMesh* m = scene->mMeshes[node->mMeshes[i]];
            Mesh* mesh = BuildMesh(m, world, offset, scale);
            model->AddPart(mesh, matCache[m->mMaterialIndex]);
        }
        for (unsigned i = 0; i < node->mNumChildren; i++)
            ProcessNode(node->mChildren[i], scene, world, model, matCache, offset, scale);
    }
}

Model* LoadModelWithAssimp(const std::string& path)
{
    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(path,
        aiProcess_Triangulate |
        aiProcess_GenSmoothNormals |
        aiProcess_JoinIdenticalVertices);

    if (!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !scene->mRootNode)
    {
        std::cerr << "Assimp yukleyemedi: " << path
                  << " (" << importer.GetErrorString() << ")" << std::endl;
        return nullptr;
    }

    std::filesystem::path baseDir = std::filesystem::path(path).parent_path();
    Model* model = new Model();

    // Once tum malzemeleri coz; mesh'ler mMaterialIndex ile bunlara bakacak.
    std::vector<Material> matCache;
    matCache.reserve(scene->mNumMaterials);
    for (unsigned i = 0; i < scene->mNumMaterials; i++)
        matCache.push_back(BuildMaterial(scene, scene->mMaterials[i], baseDir, model));

    // Normalize: modeli orijine ortala (X,Z), zemine oturt (Y=alt), makul boyuta olcekle
    aiVector3D mn(1e30f, 1e30f, 1e30f), mx(-1e30f, -1e30f, -1e30f);
    ComputeBounds(scene->mRootNode, scene, aiMatrix4x4(), mn, mx);
    aiVector3D size = mx - mn;
    float maxDim = std::max(size.x, std::max(size.y, size.z));
    float scale = (maxDim > 0.0f) ? (NORMALIZE_TARGET_SIZE / maxDim) : 1.0f;
    // X,Z merkezden; Y ise alttan (mn.y) -> model zemin ustunde durur
    aiVector3D offset((mn.x + mx.x) * 0.5f, mn.y, (mn.z + mx.z) * 0.5f);

    ProcessNode(scene->mRootNode, scene, aiMatrix4x4(), model, matCache, offset, scale);

    std::cout << "Assimp model yuklendi: " << path << " ("
              << scene->mNumMeshes << " mesh, " << scene->mNumMaterials << " malzeme, "
              << "olcek=" << scale << ")" << std::endl;
    return model;
}
