#version 330 core
in vec3 Normal;
out vec4 FragColor;

uniform vec3 objectColor;
uniform vec3 lightDirection;    // isigin GELDIGI yon (gunes -> sahne)
uniform vec3 lightColor;
uniform float ambientStrength;

void main()
{
    // Rasterizer normali ucgen boyunca interpolate eder, uzunlugu bozulur -> normalize sart
    vec3 norm = normalize(Normal);

    // Diffuse: yuzey isiga ne kadar dik bakiyorsa o kadar parlak.
    // dot icin isigin geldigi yonun TERSI lazim (yuzeyden isiga bakan vektor).
    // max(..., 0.0): isiga sirtini donen yuzeyler negatif degil, 0 alir.
    float diff = max(dot(norm, -lightDirection), 0.0);

    // ambient (taban aydinlik) + diffuse (yon bagimli aydinlik)
    vec3 lighting = (ambientStrength + diff) * lightColor;

    FragColor = vec4(lighting * objectColor, 1.0);
}
