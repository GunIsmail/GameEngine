#include "MtlLoader.h"
#include <fstream>
#include <sstream>
#include <iostream>

namespace
{
    // satir basi/sonu bosluklarini ve \r (Windows satir sonu) temizler
    std::string Trim(const std::string& s)
    {
        size_t start = s.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) return "";
        size_t end = s.find_last_not_of(" \t\r\n");
        return s.substr(start, end - start + 1);
    }
}

bool LoadMtl(const std::string& path, std::unordered_map<std::string, MtlMaterial>& out)
{
    std::ifstream file(path);
    if (!file.is_open())
    {
        std::cerr << "MTL dosyasi acilamadi: " << path << std::endl;
        return false;
    }

    std::string currentName;   // su an doldurdugumuz malzemenin adi
    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string prefix;
        iss >> prefix;

        if (prefix == "newmtl")
        {
            // malzeme adi bosluk icerebilir ("Blue Metallic"); OBJ'deki usemtl ile
            // ayni sekilde tum satiri alip trim etmeliyiz, yoksa anahtarlar tutmaz.
            std::string rest;
            std::getline(iss, rest);
            currentName = Trim(rest);
            out[currentName]; // haritada bos malzeme olustur (varsayilanlarla)
        }
        else if (prefix == "Kd" && !currentName.empty())
        {
            float r, g, b;
            iss >> r >> g >> b;
            out[currentName].diffuseColor = glm::vec3(r, g, b);
        }
        else if (prefix == "map_Kd" && !currentName.empty())
        {
            // map_Kd bazen "-o 1 1 -s 1 1 dosya.png" gibi opsiyonlar tasir.
            // Basit yaklasim: satirin geri kalanini al, son bosluktan sonrasi = dosya adi.
            std::string rest;
            std::getline(iss, rest);
            rest = Trim(rest);
            size_t lastSpace = rest.find_last_of(" \t");
            std::string fileName = (lastSpace == std::string::npos) ? rest : rest.substr(lastSpace + 1);
            out[currentName].diffuseMap = fileName;
        }
    }

    std::cout << "MTL yuklendi: " << path << " (" << out.size() << " malzeme)" << std::endl;
    return true;
}
