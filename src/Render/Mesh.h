
// MESH.h Aslında bir geometriyi temsil eden bir sınıftır. Bu sınıf, OpenGL'de bir mesh'in vertex verilerini ve çizim işlemlerini yönetir. 
// Mesh sınıfı, vertex verilerini alır, OpenGL buffer'larını oluşturur ve çizim işlemlerini gerçekleştirir.

#pragma once
#include <glad/glad.h>

class Mesh
{
public:
    Mesh(float* vertices, int vertexCount);
    Mesh(const float* vertices, int vertexCount,
         const unsigned int* indices, int indexCount);
    ~Mesh();

    Mesh(const Mesh&) = delete;           
    Mesh& operator=(const Mesh&) = delete; // kopyalama ve assignment islemleri engellenir.

    void Draw();

private:
    unsigned int VAO, VBO;
    unsigned int EBO = 0;
    int indexCount = 0;
    int vertexCount;
};
