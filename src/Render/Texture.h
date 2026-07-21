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

    // Sikistirilmis resim baytlarindan (png/jpg blob) yukler. FBX gomulu
    // dokular icin: dosya degil, bellekteki kodlanmis resim.
    static Texture* FromMemory(const unsigned char* data, int length);

    // Ham piksel dizisinden yukler (zaten decode edilmis). channels = 3 veya 4.
    static Texture* FromRawPixels(const unsigned char* pixels, int width, int height, int channels);

    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    // Dokuyu verilen texture unit'ine baglar (shader'daki sampler bu unit'i okur).
    void Bind(unsigned int unit = 0) const;

    unsigned int ID = 0;

private:
    Texture() = default; // sadece factory'ler uretir

    // decode edilmis piksellerden GPU dokusu kurar (private ctor'a erisir)
    static Texture* MakeTexture(const unsigned char* data, int width, int height, int channels);
};
