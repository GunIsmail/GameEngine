#include "Texture.h"
#include <iostream>

// stb_image.h header-only bir kutuphane. Fonksiyon govdelerinin DERLENMESI icin
// tam olarak BIR .cpp dosyasinda bu makro tanimlanmali; digerlerinde sadece
// baslik include edilir. Burasi o tek yer.
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

// Ortak GPU yukleme: decode edilmis piksellerden bir Texture uretir.
// data'nin sahipligi cagirana aittir (burada serbest birakilmaz).
Texture* Texture::MakeTexture(const unsigned char* data, int width, int height, int channels)
{
    GLenum format = GL_RGB;
    if (channels == 1) format = GL_RED;
    else if (channels == 3) format = GL_RGB;
    else if (channels == 4) format = GL_RGBA;

    Texture* tex = new Texture();
    glGenTextures(1, &tex->ID);
    glBindTexture(GL_TEXTURE_2D, tex->ID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glPixelStorei(GL_UNPACK_ALIGNMENT, (channels == 1) ? 1 : 4);

    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
    return tex;
}

Texture* Texture::FromFile(const std::string& path)
{
    // OpenGL doku koordinatinin (0,0)'i sol-alt; resim dosyalari sol-usttan baslar.
    stbi_set_flip_vertically_on_load(true);

    int width, height, channels;
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 0);
    if (!data)
    {
        std::cerr << "Doku yuklenemedi: " << path
                  << " (" << stbi_failure_reason() << ")" << std::endl;
        return nullptr;
    }

    Texture* tex = MakeTexture(data, width, height, channels);
    stbi_image_free(data);
    std::cout << "Doku yuklendi: " << path
              << " (" << width << "x" << height << ", " << channels << " kanal)" << std::endl;
    return tex;
}

Texture* Texture::FromMemory(const unsigned char* data, int length)
{
    stbi_set_flip_vertically_on_load(true);

    int width, height, channels;
    unsigned char* pixels = stbi_load_from_memory(data, length, &width, &height, &channels, 0);
    if (!pixels)
    {
        std::cerr << "Gomulu doku cozulemedi (" << stbi_failure_reason() << ")" << std::endl;
        return nullptr;
    }

    Texture* tex = MakeTexture(pixels, width, height, channels);
    stbi_image_free(pixels);
    std::cout << "Gomulu doku yuklendi (" << width << "x" << height
              << ", " << channels << " kanal)" << std::endl;
    return tex;
}

Texture* Texture::FromRawPixels(const unsigned char* pixels, int width, int height, int channels)
{
    if (!pixels || width <= 0 || height <= 0) return nullptr;
    return MakeTexture(pixels, width, height, channels);
}

Texture::~Texture()
{
    glDeleteTextures(1, &ID);
}

void Texture::Bind(unsigned int unit) const
{
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, ID);
}
