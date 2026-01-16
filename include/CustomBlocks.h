#ifndef CUSTOM_BLOCKS_H
#define CUSTOM_BLOCKS_H

#include "Block.h"
#include <iostream>

// ==========================================
// Bloco Cubo Padrão (Para Pedra, Terra, etc)
// ==========================================
class BlockCube : public Block {
public:
    BlockCube(int id, std::string name, int tex) : Block(id, name, tex) {}
};

// ==========================================
// Bloco de Grama (Multi-textura)
// ==========================================
class BlockGrass : public BlockCube {
public:
    // Começa com a textura 1 (Terra) como padrão
    BlockGrass(int id) : BlockCube(id, "Grass", 1) {}

    int getTextureFace(int faceIndex) override {
        // Se for TOPO (4), usa a Grama Lateral (3) 
        if (faceIndex == 4) return 4; 
        
        // Se for BAIXO (5), usa a Terra (1)
        if (faceIndex == 5) return 1;

        // Lados (0, 1, 2, 3) usam a Grama Lateral (3)
        return 3; 
    }
};

// ==========================================
// Bloco de Areia (Com Física)
// ==========================================
class BlockSand : public BlockCube {
public:
    BlockSand(int id, int tex) : BlockCube(id, "Sand", tex) {}

    void onUpdate(int x, int y, int z, Chunk* chunk) override {
        // Lógica de gravidade futura
    }
};

// ==========================================
// Bloco Customizado (Ex: Flor ou Modelo .OBJ)
// ==========================================
class BlockCustom : public Block {
public:
    BlockCustom(int id, int tex) : Block(id, "Custom", tex, false) {}

    void addToMesh(MeshData& data, bool* neighbors) override {
        // Desenha triângulo simples
        float x = data.x + 0.5f; 
        float y = data.y;
        float z = data.z + 0.5f;
        
        float f[] = {
            x-0.2f, y, z, 0,0,  x+0.2f, y, z, 1,0,  x, y+0.5f, z, 0.5f, 1
        };
        data.vertices->insert(data.vertices->end(), std::begin(f), std::end(f));
    }
};

#endif