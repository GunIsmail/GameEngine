#include "ObjLoader.h"
#include <fstream>       // dosya okuma (ifstream)
#include <sstream>       // satiri kelime kelime parcalamak icin (istringstream)
#include <iostream>
#include <unordered_map>

// OBJ formati satir bazli, duz metin bir formattir. Kullandigimiz satirlar:
//   v  -0.5 0.5 0.0      -> vertex pozisyonu (x y z)
//   vn  0.0 1.0 0.0      -> normal vektoru (yuzeyin baktigi yon)
//   f  13/1/5 46/2/5 ... -> ucgen; token = pozIdx/uvIdx/normalIdx (1'den baslar!)
//
// ZORLUK: OBJ pozisyon ve normali AYRI index'ler, OpenGL ise tek index ister.
// Cozum (deduplication): her benzersiz "pozIdx/normalIdx" kombinasyonu icin BIR
// birlesik vertex (6 float) uretilir; ayni kombinasyon tekrar gelirse onceki
// vertex'in index'i tekrar kullanilir. Boylece EBO'nun tasarruf amaci korunur.

namespace
{
    // "13/1/5" gibi bir face token'indan pozisyon ve normal index'lerini cikarir.
    // Desteklenen bicimler: "13" | "13/1" | "13/1/5" | "13//5"
    // Normal yoksa normalIndex = -1 doner.
    void ParseFaceToken(const std::string& token, int& posIndex, int& normalIndex)
    {
        posIndex = std::stoi(token) - 1; // stoi ilk '/' de durur; OBJ 1-tabanli
        normalIndex = -1;

        size_t firstSlash = token.find('/');
        if (firstSlash == std::string::npos) return;
        size_t secondSlash = token.find('/', firstSlash + 1);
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
    std::vector<float> normals;   // 3'erli: nx ny nz

    // dedup haritasi: "pozIdx/normalIdx" kombinasyonu -> outVertices'teki index
    // Anahtar tek sayiya sikistirilir: (pozIdx << 32) | normalIdx
    std::unordered_map<long long, unsigned int> uniqueVertices;

    auto getCombinedIndex = [&](int posIndex, int normalIndex) -> unsigned int
    {
        long long key = ((long long)posIndex << 32) | (unsigned int)(normalIndex + 1);
        auto it = uniqueVertices.find(key);
        if (it != uniqueVertices.end())
        {
            return it->second; // bu kombinasyon daha once uretildi
        }

        // yeni birlesik vertex uret: pozisyon (3) + normal (3)
        unsigned int newIndex = (unsigned int)(outVertices.size() / 6);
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
                int posIndex, normalIndex;
                ParseFaceToken(token, posIndex, normalIndex);
                faceIndices.push_back(getCombinedIndex(posIndex, normalIndex));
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
              << " (" << outVertices.size() / 6 << " vertex, "
              << outIndices.size() / 3 << " ucgen)" << std::endl;
    return true;
}
