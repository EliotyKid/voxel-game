#version 330 core

out vec4 FragColor;

in vec2 TexCoords;
in vec3 WorldPos;
in mat3 TBN;

// Texturas do Material (PBR)
uniform sampler2D albedo;            // Cor
uniform sampler2D normalMap;         // Relevo
uniform sampler2D metallicRoughness; // Brilho/Metal

// Luzes e Câmera
uniform vec3 camPos;
uniform vec3 lightPos;
uniform vec3 lightColor;

const float PI = 3.14159265359;

void main() {
    // --- 1. LER COR (ALBEDO) ---
    vec4 texColor = texture(albedo, TexCoords);
    vec3 albedoColor;
    
    // PROTEÇÃO: Se a textura for invisível/preta (erro de carregamento ou falta de textura)
    // Usamos um cinza padrão para você enxergar o boneco.
    if(texColor.a < 0.1 && length(texColor.rgb) < 0.1) {
        albedoColor = vec3(0.6, 0.6, 0.6); // Cinza Padrão
    } else {
        albedoColor = pow(texColor.rgb, vec3(2.2)); // Gamma Correction
    }

    // --- 2. LER NORMAL (RELEVO) ---
    vec3 normalSample = texture(normalMap, TexCoords).rgb;
    vec3 normal;
    
    // Se não tiver normal map, usa a geometria pura
    if (length(normalSample) < 0.1) {
        normal = normalize(TBN[2]); 
    } else {
        normal = normalize(normalSample * 2.0 - 1.0);
        normal = normalize(TBN * normal);
    }

    // --- 3. LER METAL/RUGOSIDADE ---
    vec3 mr = texture(metallicRoughness, TexCoords).rgb;
    float metallic = mr.b;
    float roughness = mr.g;

    // Proteção contra roughness 0 (que gera espelho preto se não tiver skybox)
    if (roughness < 0.05) roughness = 0.6; 

    // --- 4. CÁLCULO DE LUZ PBR ---
    vec3 N = normal;
    vec3 V = normalize(camPos - WorldPos);
    vec3 L = normalize(lightPos - WorldPos);
    vec3 H = normalize(V + L);

    // Fresnel (Reflexo nas bordas)
    vec3 F0 = mix(vec3(0.04), albedoColor, metallic);
    vec3 F = F0 + (1.0 - F0) * pow(1.0 - dot(H, V), 5.0);

    // Especular (Brilho)
    // Usando Blinn-Phong modificado para simular PBR barato
    float specPower = max(dot(N, H), 0.0);
    float specHardness = (1.0 - roughness) * 128.0;
    float specularStrength = pow(specPower, max(specHardness, 1.0));
    vec3 specular = specularStrength * F * lightColor;

    // Difusa (Cor fosca)
    vec3 kD = (vec3(1.0) - F) * (1.0 - metallic);
    vec3 diffuse = kD * albedoColor / PI;

    // Resultado da Luz
    float NdotL = max(dot(N, L), 0.0);
    vec3 Lo = (diffuse + specular) * lightColor * NdotL * 2.0; // Intensidade x2

    // Luz Ambiente (para não ficar preto na sombra)
    vec3 ambient = vec3(0.2) * albedoColor; 
    
    vec3 color = ambient + Lo;

    // Correção de Gamma
    color = color / (color + vec3(1.0));
    color = pow(color, vec3(1.0 / 2.2));

    FragColor = vec4(color, 1.0);
}