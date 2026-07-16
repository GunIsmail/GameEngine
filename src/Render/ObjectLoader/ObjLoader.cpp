#include "ObjLoader.h"
#include <fstream>   // dosya okuma (ifstream)
#include <sstream>   // satiri kelime kelime parcalamak icin (istringstream)
#include <iostream>

// OBJ formati satir bazli, duz metin bir formattir. Bizi ilgilendiren iki satir tipi:
//   v  -0.5 0.5 0.0      -> bir kose noktasinin (vertex) x y z pozisyonu
//   f  1/1/1 2/2/1 3/3/1 -> bir ucgen; sayilar vertex listesine index (1'den baslar!)
// f satirindaki her token "pozisyon/uv/normal" seklindedir; simdilik sadece
// pozisyon index'ini kullaniyoruz cunku shader'imiz yalnizca pozisyon okuyor.
// vt (uv), vn (normal), # (yorum), o, s, usemtl gibi satirlar simdilik atlanir.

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

    std::string line;
    while (std::getline(file, line))
    {
        // satiri bir "kelime akisina" cevir: >> operatoru bosluklardan boler
        std::istringstream iss(line);
        std::string prefix;
        iss >> prefix; // satirin ilk kelimesi: "v", "f", "vt", "#" ...

        if (prefix == "v")
        {
            float x, y, z;
            iss >> x >> y >> z;
            outVertices.push_back(x);
            outVertices.push_back(y);
            outVertices.push_back(z);
        }
        else if (prefix == "f")
        {
            // Bir face satirindaki tum tokenlari topla.
            // Ucgen ise 3 token gelir; dortgen ise 4 (triangulate edilmemis export).
            std::vector<unsigned int> faceIndices;
            std::string token;
            while (iss >> token) // satir bitene kadar token oku
            {
                // token "5" ya da "5/3/2" ya da "5//2" olabilir.
                // stoi ilk sayiyi okur, '/' gorunce durur -> bize pozisyon index'i yeter.
                // OBJ 1'den saymaya baslar, C++ dizileri 0'dan -> 1 cikariyoruz.
                faceIndices.push_back((unsigned int)std::stoi(token) - 1);
            }

            // Fan triangulation: n koseli yuzeyi (v0,v1,v2), (v0,v2,v3), ... ucgenlerine boler.
            // Ucgen icin dongu 1 kez doner, yani normal durumda ekstra is yok.
            for (size_t i = 1; i + 1 < faceIndices.size(); i++)
            {
                outIndices.push_back(faceIndices[0]);
                outIndices.push_back(faceIndices[i]);
                outIndices.push_back(faceIndices[i + 1]);
            }
        }
        // diger tum satir tipleri sessizce atlanir
    }

    if (outVertices.empty() || outIndices.empty())
    {
        std::cerr << "OBJ dosyasinda kullanilabilir veri yok: " << path << std::endl;
        return false;
    }

    std::cout << "OBJ yuklendi: " << path
              << " (" << outVertices.size() / 3 << " vertex, "
              << outIndices.size() / 3 << " ucgen)" << std::endl;
    return true;
}
