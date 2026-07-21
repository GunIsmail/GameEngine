#pragma once
#include <glad/glad.h>
#include <string>

// Bir 2B dokuyu (resim) GPU'ya yukleyip yoneten sinif.
// Mesh gibi bir GPU kaynaginin (texture id) sahibidir -> kopyalanamaz (RAII).
class Texture
{
public:
    // Resmi dosyadan okuyup GPU'ya yukler. Basarisizsa nullptr doner.
    static Texture* FromFile(const std::string& path);
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    // Dokuyu verilen texture unit'ine baglar (shader'daki sampler bu unit'i okur).
    void Bind(unsigned int unit = 0) const;

    unsigned int ID = 0;

private:
    Texture() = default; // sadece FromFile uretir
};
