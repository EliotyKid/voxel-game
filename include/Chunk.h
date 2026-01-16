#ifndef CHUNK_H
#define CHUNK_H

#include <glad/glad.h>
#include <vector>
#include <glm/glm.hpp>

// Tamanho do Chunk (16x16x16)
const int CHUNK_SIZE = 16;

class Chunk {
public:
    // Matriz de IDs dos blocos (0 = Ar, 1 = Pedra, etc)
    uint8_t blocks[CHUNK_SIZE][CHUNK_SIZE][CHUNK_SIZE];

    unsigned int VAO, VBO;
    std::vector<float> vertices; // Lista dinâmica de vértices
    int vertexCount;             // Quantos vértices desenhar

    Chunk();
    ~Chunk();

    // Reconstrói a malha 3D (chame isso após mudar um bloco)
    void updateMesh();

    // Renderiza o chunk
    void draw();

    // Verifica se existe um bloco sólido em uma posição (para colisão e raycast)
    bool hasBlock(int x, int y, int z);

    // Altera um bloco e atualiza o visual imediatamente
    void setBlock(int x, int y, int z, int type);
};

#endif