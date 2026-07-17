#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>

class Shader
{
    public:
        // dogrudan GLSL kaynak kodu ile olusturur
        Shader(const char* vertexSource, const char* fragmentSource);
        ~Shader();

        // .vert/.frag dosyalarini okuyup shader olusturan factory.
        // Constructor ile ayni imzaya sahip olamayacagi icin static fonksiyon.
        // Dosya okunamazsa nullptr doner.
        static Shader* FromFiles(const std::string& vertexPath, const std::string& fragmentPath);

        void use();
        unsigned int ID;
};
