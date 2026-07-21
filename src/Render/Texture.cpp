#include "Texture.h"
#include <iostream>

// stb_image.h header-only bir kutuphane. Fonksiyon govdelerinin DERLENMESI icin
// tam olarak BIR .cpp dosyasinda bu makro tanimlanmali; digerlerinde sadece
// baslik include edilir. Burasi o tek yer.
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

Texture* Texture::FromFile(const std::string& path)
{
    // OpenGL doku koordinatinin (0,0)'i sol-alt; resim dosyalari sol-usttan baslar.
    // Bu bayrak resmi dikey cevirir ki UV'ler dogru otursun.
    stbi_set_flip_vertically_on_load(true);

    int width, height, channels;
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 0);
    if (!data)
    {
        std::cerr << "Doku yuklenemedi: " << path
                  << " (" << stbi_failure_reason() << ")" << std::endl;
        return nullptr;
    }

    // kanal sayisina gore OpenGL format sec (gri/rgb/rgba)
    GLenum format = GL_RGB;
    if (channels == 1) format = GL_RED;
    else if (channels == 3) format = GL_RGB;
    else if (channels == 4) format = GL_RGBA;

    Texture* tex = new Texture();
    glGenTextures(1, &tex->ID);
    glBindTexture(GL_TEXTURE_2D, tex->ID);

    // sarma (tekrarlama) ve filtreleme ayarlari
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // 1-kanalli veride satir hizalamasini gevset (aksi halde bozuk gorunur)
    glPixelStorei(GL_UNPACK_ALIGNMENT, (channels == 1) ? 1 : 4);

    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data); // GPU'ya kopyalandi, CPU tarafi serbest
    std::cout << "Doku yuklendi: " << path
              << " (" << width << "x" << height << ", " << channels << " kanal)" << std::endl;
    return tex;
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
