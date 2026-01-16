#include "Chunk.h"
#include "BlockManager.h" // Essencial para saber como desenhar cada ID
#include <iostream>

Chunk::Chunk() {
    // 1. GERAÇÃO DO TERRENO INICIAL
    // Cria uma plataforma 16x16x4
    for (int x = 0; x < CHUNK_SIZE; x++) {
        for (int y = 0; y < CHUNK_SIZE; y++) {
            for (int z = 0; z < CHUNK_SIZE; z++) {
                
                if (y < 3) {
                    blocks[x][y][z] = 1; // Camadas 0, 1, 2 = Pedra
                }
                else if (y == 3) {
                    blocks[x][y][z] = 3; // Camada 3 = Grama (ID 3 no seu CustomBlocks)
                }
                else {
                    blocks[x][y][z] = 0; // Acima disso = Ar
                }

            }
        }
    }

    // 2. PREPARAÇÃO OPENGL
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    // 3. GERA A MALHA PELA PRIMEIRA VEZ
    updateMesh();
}

Chunk::~Chunk() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

// Verifica se tem bloco (seguro contra crash de array)
bool Chunk::hasBlock(int x, int y, int z) {
    if (x < 0 || x >= CHUNK_SIZE || 
        y < 0 || y >= CHUNK_SIZE || 
        z < 0 || z >= CHUNK_SIZE) {
        return false;
    }
    
    // Pega o bloco do Gerenciador para ver se é sólido
    // (Se retornar NULL, assume que é ar/falso)
    Block* b = BlockManager::get(blocks[x][y][z]);
    if (b == nullptr) return false;
    
    return b->isSolid;
}

// Função nova para modificar o terreno
void Chunk::setBlock(int x, int y, int z, int type) {
    if (x < 0 || x >= CHUNK_SIZE || 
        y < 0 || y >= CHUNK_SIZE || 
        z < 0 || z >= CHUNK_SIZE) {
        return;
    }

    // Altera o dado na memória
    blocks[x][y][z] = type;

    // IMPORTANTE: Recalcula a malha para o bloco sumir/aparecer visualmente
    updateMesh();
}

void Chunk::updateMesh() {
    vertices.clear();
    vertexCount = 0;

    MeshData data;
    data.vertices = &vertices;

    for (int x = 0; x < CHUNK_SIZE; x++) {
        for (int y = 0; y < CHUNK_SIZE; y++) {
            for (int z = 0; z < CHUNK_SIZE; z++) {
                
                int id = blocks[x][y][z];
                if (id == 0) continue; // Ar não desenha

                // Pega a definição do bloco (Texturas, formato, etc)
                Block* block = BlockManager::get(id);
                if (block == nullptr) continue;

                data.x = (float)x;
                data.y = (float)y;
                data.z = (float)z;

                // Face Culling: Só desenha se o vizinho não for sólido
                bool neighbors[6];
                neighbors[0] = hasBlock(x, y, z + 1); // Front
                neighbors[1] = hasBlock(x, y, z - 1); // Back
                neighbors[2] = hasBlock(x - 1, y, z); // Left
                neighbors[3] = hasBlock(x + 1, y, z); // Right
                neighbors[4] = hasBlock(x, y + 1, z); // Top
                neighbors[5] = hasBlock(x, y - 1, z); // Bottom

                // O Bloco decide como se desenhar (Cubo, planta, etc)
                block->addToMesh(data, neighbors);
            }
        }
    }

    // Envia para GPU
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    // Layout: 3 floats (Pos) + 2 floats (UV) = 5 floats total
    // Posição (0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // Textura (1)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    vertexCount = vertices.size() / 5;
}

void Chunk::draw() {
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
}