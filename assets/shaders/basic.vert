#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aUV;

out vec3 Normal; // fragment shader'a tasinacak
out vec3 FragPos;
out vec2 TexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
FragPos = vec3(model*vec4(aPos,1.0));
    // Normali dunya uzayina cevir. Neden model matrisiyle degil de
    // "normal matrisi" (transpose(inverse(model))) ile?
    // Non-uniform scale'de normaller yamulur; bu formul onu duzeltir.
    // Sadece rotasyon+translation varsa ikisi ayni sonucu verir.
    Normal = mat3(transpose(inverse(model))) * aNormal;
    TexCoord = aUV;
}
