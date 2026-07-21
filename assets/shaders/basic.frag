#version 330 core
in vec3 Normal;
in vec3 FragPos;
in vec2 TexCoord;
out vec4 FragColor;

uniform vec3 objectColor;
uniform vec3 lightDirection;    // isigin GELDIGI yon (gunes -> sahne)
uniform vec3 lightColor;
uniform float ambientStrength;
uniform vec3 viewPos;           // kameranin dunya konumu
uniform float specularStrength; // parlama siddeti
uniform float shininess;        // parlama keskinligi (buyuk = kucuk/keskin leke)

uniform sampler2D diffuseTexture; // parcanin dokusu (varsa)
uniform int useTexture;           // 1 = dokudan ornekle, 0 = objectColor kullan

void main()
{
    // Rasterizer normali ucgen boyunca interpolate eder, uzunlugu bozulur -> normalize sart
    vec3 norm = normalize(Normal);

    // Diffuse: yuzey isiga ne kadar dik bakiyorsa o kadar parlak.
    // dot icin isigin geldigi yonun TERSI lazim (yuzeyden isiga bakan vektor).
    float diff = max(dot(norm, -lightDirection), 0.0);

    // Specular: isik yuzeyden seker (reflect), sekme yonu bakis yonumuzle
    // ortusuyorsa parlama gorulur. Kameraya bagli oldugu icin gezince kayar.
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(lightDirection, norm); // reflect GELEN yonu ister, eksisiz
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
    vec3 specular = specularStrength * spec * lightColor;

    // ambient (taban) + diffuse (yon bagimli) + specular (parlama)
    vec3 lighting = (ambientStrength + diff) * lightColor + specular;

    // taban renk: doku varsa dokudan ornekle, yoksa duz objectColor
    vec3 baseColor = (useTexture == 1) ? texture(diffuseTexture, TexCoord).rgb : objectColor;

    FragColor = vec4(lighting * baseColor, 1.0);
}
