#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>


class Shader
{
    public:
        Shader(const char* vertexPath, const char* fragmentPath);
        ~Shader();
        void use();
        unsigned int ID;

};




