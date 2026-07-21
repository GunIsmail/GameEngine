#include "Mesh.h"


// Vertex formati: pozisyon(3) + normal(3) + uv(2) = 8 float/vertex
static void SetupVertexAttributes()
{
    const int stride = 8 * sizeof(float);
    // location 0 = pozisyon
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(0);
    // location 1 = normal
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // location 2 = uv (doku koordinati)
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
}

Mesh::Mesh(float* vertices, int count)
{
    vertexCount = count;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertexCount * 8 * sizeof(float), vertices, GL_STATIC_DRAW);

    SetupVertexAttributes();
}
// dosyadan yuklenen index'li meshler icin constructor
Mesh::Mesh(const float* vertices, int vertexCount,
           const unsigned int* indices, int indexCount)
    : vertexCount(vertexCount), indexCount(indexCount)
{
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertexCount * 8 * sizeof(float), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexCount * sizeof(unsigned int), indices, GL_STATIC_DRAW);

    SetupVertexAttributes();
}

Mesh::~Mesh()
{
    
    glDeleteBuffers(1, &EBO);
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    
}

//Bunu unutursan yanlış nesnenin verisiyle çizim yapılır.
void Mesh::Draw()
{
    glBindVertexArray(VAO);
    if(indexCount>0)
    {
        glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
        
    }
    else 
    {
        glDrawArrays(GL_TRIANGLES, 0, vertexCount); 
    }
}
