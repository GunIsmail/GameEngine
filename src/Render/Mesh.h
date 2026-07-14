
// MESH.h Aslında bir geometriyi temsil eden bir sınıftır. Bu sınıf, OpenGL'de bir mesh'in vertex verilerini ve çizim işlemlerini yönetir. 
// Mesh sınıfı, vertex verilerini alır, OpenGL buffer'larını oluşturur ve çizim işlemlerini gerçekleştirir.

#pragma once
#include <glad/glad.h>

class Mesh
{
public:
    Mesh(float* vertices, int vertexCount);
    ~Mesh();

    void Draw();

private:
    unsigned int VAO, VBO;
    int vertexCount;
};
