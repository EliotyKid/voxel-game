#ifndef MESH_H
#define MESH_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>
#include <vector>

// --- CORREÇÃO AQUI ---
// Forward Declaration: Avisa que a classe Shader existe.
// Isso evita o erro C2061 sem precisar incluir o arquivo inteiro aqui.
class Shader; 
// ---------------------

struct Vertex {
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;
    glm::vec3 Tangent;
};

struct Texture {
    unsigned int id;
    std::string type;
    std::string path;
};

class Mesh {
public:
    std::vector<Vertex>       vertices;
    std::vector<unsigned int> indices;
    std::vector<Texture>      textures;
    unsigned int VAO;

    Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures);
    
    // Agora o compilador sabe que 'Shader' é uma classe
    void Draw(Shader* shader);

private:
    unsigned int VBO, EBO;
    void setupMesh();
};

#endif