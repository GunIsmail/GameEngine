#include "ObjLoader.h"
#include <fstream>       // dosya okuma (ifstream)
#include <sstream>       // satiri kelime kelime parcalamak icin (istringstream)
#include <iostream>
#include <unordered_map>

// OBJ formati satir bazli, duz metin bir formattir. Kullandigimiz satirlar:
//   v  -0.5 0.5 0.0      -> vertex pozisyonu (x y z)
//   vt 0.5 0.5           -> doku koordinati (u v)
//   vn  0.0 1.0 0.0      -> normal vektoru (yuzeyin baktigi yon)
//   f  13/1/5 46/2/5 ... -> ucgen; token = pozIdx/uvIdx/normalIdx (1'den baslar!)
//
// ZORLUK: OBJ pozisyon/uv/normali AYRI index'ler, OpenGL ise tek index ister.
// Cozum (deduplication): her benzersiz "pozIdx/uvIdx/normalIdx" kombinasyonu icin
// BIR birlesik vertex (8 float) uretilir; ayni kombinasyon tekrar gelirse onceki
// vertex'in index'i tekrar kullanilir. Boylece EBO'nun tasarruf amaci korunur.

namespace
{
    // satir sonu bosluklari/\r temizler; mtllib ve usemtl adlari bosluk icerebilir
    std::string Trim(const std::string& s)
    {
        size_t start = s.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) return "";
        size_t end = s.find_last_not_of(" \t\r\n");
        return s.substr(start, end - start + 1);
    }

    // birlesik vertex'i (8 float) hedef listeye yazar; ham global listelerden okur.
    void PushCombinedVertex(std::vector<float>& out,
                            const std::vector<float>& positions,
                            const std::vector<float>& uvs,
                            const std::vector<float>& normals,
                            int posIndex, int uvIndex, int normalIndex)
    {
        out.push_back(positions[posIndex * 3 + 0]);
        out.push_back(positions[posIndex * 3 + 1]);
        out.push_back(positions[posIndex * 3 + 2]);
        if (normalIndex >= 0)
        {
            out.push_back(normals[normalIndex * 3 + 0]);
            out.push_back(normals[normalIndex * 3 + 1]);
            out.push_back(normals[normalIndex * 3 + 2]);
        }
        else { out.push_back(0.0f); out.push_back(1.0f); out.push_back(0.0f); }
        if (uvIndex >= 0)
        {
            out.push_back(uvs[uvIndex * 2 + 0]);
            out.push_back(uvs[uvIndex * 2 + 1]);
        }
        else { out.push_back(0.0f); out.push_back(0.0f); }
    }

    // "13/1/5" gibi bir face token'indan pozisyon, uv ve normal index'lerini cikarir.
    // Desteklenen bicimler: "13" | "13/1" | "13/1/5" | "13//5"
    // Eksik olan index -1 doner.
    void ParseFaceToken(const std::string& token, int& posIndex, int& uvIndex, int& normalIndex)
    {
        posIndex = std::stoi(token) - 1; // stoi ilk '/' de durur; OBJ 1-tabanli
        uvIndex = -1;
        normalIndex = -1;

        size_t firstSlash = token.find('/');
        if (firstSlash == std::string::npos) return;

        // ilk ile ikinci slash arasi = uv parcasi ("13//5" ise bos olur)
        size_t secondSlash = token.find('/', firstSlash + 1);
        std::string uvPart = token.substr(firstSlash + 1,
            (secondSlash == std::string::npos ? std::string::npos : secondSlash - firstSlash - 1));
        if (!uvPart.empty())
        {
            uvIndex = std::stoi(uvPart) - 1;
        }

        if (secondSlash == std::string::npos) return;
        std::string normalPart = token.substr(secondSlash + 1);
        if (!normalPart.empty())
        {
            normalIndex = std::stoi(normalPart) - 1;
        }
    }
}

bool LoadObj(const std::string& path,
             std::vector<float>& outVertices,
             std::vector<unsigned int>& outIndices)
{
    std::ifstream file(path);
    if (!file.is_open())
    {
        std::cerr << "OBJ dosyasi acilamadi: " << path << std::endl;
        return false;
    }

    // dosyadan okunan ham listeler (henuz birlestirilmemis)
    std::vector<float> positions; // 3'erli: x y z
    std::vector<float> uvs;       // 2'serli: u v
    std::vector<float> normals;   // 3'erli: nx ny nz

    // dedup haritasi: "pozIdx/uvIdx/normalIdx" kombinasyonu -> outVertices'teki index.
    // Uc index'i 64 bit'e sikistirmak buyuk modellerde tasabilir; string anahtar
    // her boyutta guvenli ve okunur (mercedes ~1.5M cagri, yine de hizli yuklenir).
    std::unordered_map<std::string, unsigned int> uniqueVertices;

    auto getCombinedIndex = [&](int posIndex, int uvIndex, int normalIndex) -> unsigned int
    {
        std::string key = std::to_string(posIndex) + "/" +
                          std::to_string(uvIndex) + "/" +
                          std::to_string(normalIndex);
        auto it = uniqueVertices.find(key);
        if (it != uniqueVertices.end())
        {
            return it->second; // bu kombinasyon daha once uretildi
        }

        // yeni birlesik vertex uret: pozisyon (3) + normal (3) + uv (2)
        unsigned int newIndex = (unsigned int)(outVertices.size() / 8);
        outVertices.push_back(positions[posIndex * 3 + 0]);
        outVertices.push_back(positions[posIndex * 3 + 1]);
        outVertices.push_back(positions[posIndex * 3 + 2]);
        if (normalIndex >= 0)
        {
            outVertices.push_back(normals[normalIndex * 3 + 0]);
            outVertices.push_back(normals[normalIndex * 3 + 1]);
            outVertices.push_back(normals[normalIndex * 3 + 2]);
        }
        else
        {
            // dosyada normal yoksa yukari bakan guvenli varsayilan
            outVertices.push_back(0.0f);
            outVertices.push_back(1.0f);
            outVertices.push_back(0.0f);
        }
        if (uvIndex >= 0)
        {
            outVertices.push_back(uvs[uvIndex * 2 + 0]);
            outVertices.push_back(uvs[uvIndex * 2 + 1]);
        }
        else
        {
            // dosyada uv yoksa (0,0)
            outVertices.push_back(0.0f);
            outVertices.push_back(0.0f);
        }
        uniqueVertices[key] = newIndex;
        return newIndex;
    };

    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string prefix;
        iss >> prefix; // satirin ilk kelimesi: "v", "vn", "f", "#" ...

        if (prefix == "v")
        {
            float x, y, z;
            iss >> x >> y >> z;
            positions.push_back(x);
            positions.push_back(y);
            positions.push_back(z);
        }
        else if (prefix == "vt")
        {
            float u, v;
            iss >> u >> v;
            uvs.push_back(u);
            uvs.push_back(v);
        }
        else if (prefix == "vn")
        {
            float nx, ny, nz;
            iss >> nx >> ny >> nz;
            normals.push_back(nx);
            normals.push_back(ny);
            normals.push_back(nz);
        }
        else if (prefix == "f")
        {
            // face'in tum koselerini birlesik index'lere cevir
            std::vector<unsigned int> faceIndices;
            std::string token;
            while (iss >> token)
            {
                int posIndex, uvIndex, normalIndex;
                ParseFaceToken(token, posIndex, uvIndex, normalIndex);
                faceIndices.push_back(getCombinedIndex(posIndex, uvIndex, normalIndex));
            }

            // Fan triangulation: n koseli yuzeyi ucgenlere boler (ucgende 1 tur)
            for (size_t i = 1; i + 1 < faceIndices.size(); i++)
            {
                outIndices.push_back(faceIndices[0]);
                outIndices.push_back(faceIndices[i]);
                outIndices.push_back(faceIndices[i + 1]);
            }
        }
        // diger satir tipleri (vt, #, o, s, usemtl, mtllib...) simdilik atlanir
    }

    if (outVertices.empty() || outIndices.empty())
    {
        std::cerr << "OBJ dosyasinda kullanilabilir veri yok: " << path << std::endl;
        return false;
    }

    std::cout << "OBJ yuklendi: " << path
              << " (" << outVertices.size() / 8 << " vertex, "
              << outIndices.size() / 3 << " ucgen)" << std::endl;
    return true;
}

bool LoadObjModel(const std::string& path, ObjModel& out)
{
    std::ifstream file(path);
    if (!file.is_open())
    {
        std::cerr << "OBJ dosyasi acilamadi: " << path << std::endl;
        return false;
    }

    // ham global listeler (v/vt/vn tum dosya icin bir kez tanimlanir)
    std::vector<float> positions, uvs, normals;

    // her malzeme adi -> submesh index; her submesh'in kendi dedup haritasi olur
    std::unordered_map<std::string, int> matToIndex;
    std::vector<std::unordered_map<std::string, unsigned int>> dedup;
    std::string currentMat; // aktif malzeme (usemtl); bos = malzemesiz

    // verilen malzeme icin submesh'i bul/olustur, index'ini dondur
    auto ensureSubmesh = [&](const std::string& mat) -> int
    {
        auto it = matToIndex.find(mat);
        if (it != matToIndex.end()) return it->second;
        int idx = (int)out.subMeshes.size();
        out.subMeshes.emplace_back();
        out.subMeshes.back().materialName = mat;
        dedup.emplace_back();
        matToIndex[mat] = idx;
        return idx;
    };

    // bir submesh icinde birlesik vertex uret/yeniden kullan
    auto getCombinedIndex = [&](int sub, int posIndex, int uvIndex, int normalIndex) -> unsigned int
    {
        std::string key = std::to_string(posIndex) + "/" +
                          std::to_string(uvIndex) + "/" +
                          std::to_string(normalIndex);
        auto& map = dedup[sub];
        auto it = map.find(key);
        if (it != map.end()) return it->second;

        auto& verts = out.subMeshes[sub].vertices;
        unsigned int newIndex = (unsigned int)(verts.size() / 8);
        PushCombinedVertex(verts, positions, uvs, normals, posIndex, uvIndex, normalIndex);
        map[key] = newIndex;
        return newIndex;
    };

    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string prefix;
        iss >> prefix;

        if (prefix == "v")
        {
            float x, y, z; iss >> x >> y >> z;
            positions.push_back(x); positions.push_back(y); positions.push_back(z);
        }
        else if (prefix == "vt")
        {
            float u, v; iss >> u >> v;
            uvs.push_back(u); uvs.push_back(v);
        }
        else if (prefix == "vn")
        {
            float nx, ny, nz; iss >> nx >> ny >> nz;
            normals.push_back(nx); normals.push_back(ny); normals.push_back(nz);
        }
        else if (prefix == "mtllib")
        {
            std::string rest; std::getline(iss, rest);
            out.mtlLib = Trim(rest); // dosya adi bosluk icerebilir
        }
        else if (prefix == "usemtl")
        {
            std::string rest; std::getline(iss, rest);
            currentMat = Trim(rest);
        }
        else if (prefix == "f")
        {
            int sub = ensureSubmesh(currentMat);
            std::vector<unsigned int> faceIndices;
            std::string token;
            while (iss >> token)
            {
                int posIndex, uvIndex, normalIndex;
                ParseFaceToken(token, posIndex, uvIndex, normalIndex);
                faceIndices.push_back(getCombinedIndex(sub, posIndex, uvIndex, normalIndex));
            }
            auto& indices = out.subMeshes[sub].indices;
            for (size_t i = 1; i + 1 < faceIndices.size(); i++)
            {
                indices.push_back(faceIndices[0]);
                indices.push_back(faceIndices[i]);
                indices.push_back(faceIndices[i + 1]);
            }
        }
    }

    if (out.subMeshes.empty())
    {
        std::cerr << "OBJ modelinde kullanilabilir veri yok: " << path << std::endl;
        return false;
    }

    std::cout << "OBJ model yuklendi: " << path
              << " (" << out.subMeshes.size() << " parca, mtllib='" << out.mtlLib << "')" << std::endl;
    return true;
}
