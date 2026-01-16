#ifndef BLOCK_H
#define BLOCK_H

#include <vector>
#include <string>
#include <iostream>

// Forward declaration
class Chunk;

struct MeshData {
    std::vector<float>* vertices;
    float x, y, z;
};

class Block {
public:
    int id;
    std::string name;
    bool isSolid;
    
    // Mudança 1: Em vez de textureIndex fixo, temos um padrão
    int defaultTexture; 

    Block(int _id, std::string _name, int _defaultTex, bool _solid = true) 
        : id(_id), name(_name), defaultTexture(_defaultTex), isSolid(_solid) {}

    virtual ~Block() {}

    // Mudança 2: Função Virtual que define a textura por face
    // 0=Front, 1=Back, 2=Left, 3=Right, 4=Top, 5=Bottom
    virtual int getTextureFace(int faceIndex) {
        return defaultTexture; 
    }

    virtual void addToMesh(MeshData& data, bool* neighbors) {
        // neighbors: 0=Front, 1=Back, 2=Left, 3=Right, 4=Top, 5=Bottom
        if (!neighbors[0]) addFace(data, "FRONT");
        if (!neighbors[1]) addFace(data, "BACK");
        if (!neighbors[2]) addFace(data, "LEFT");
        if (!neighbors[3]) addFace(data, "RIGHT");
        if (!neighbors[4]) addFace(data, "TOP");
        if (!neighbors[5]) addFace(data, "BOTTOM");
    }

    virtual void onUpdate(int x, int y, int z, Chunk* chunk) {}

protected:
    void addFace(MeshData& data, std::string face) {
        std::vector<float> v;
        float x = data.x;
        float y = data.y;
        float z = data.z;

        // Mudança 3: Converte string para número da face
        int faceDir = 0;
        if (face == "FRONT") faceDir = 0;
        else if (face == "BACK") faceDir = 1;
        else if (face == "LEFT") faceDir = 2;
        else if (face == "RIGHT") faceDir = 3;
        else if (face == "TOP") faceDir = 4;
        else if (face == "BOTTOM") faceDir = 5;

        // Pega a textura correta para este lado
        int textureIndex = getTextureFace(faceDir);

        // --- LÓGICA DO ATLAS (Ajustada para sua imagem 3x1) ---
        const int ATLAS_WIDTH = 5; 
        const int ATLAS_HEIGHT = 1; 

        float colWidth = 1.0f / ATLAS_WIDTH;
        float rowHeight = 1.0f / ATLAS_HEIGHT;

        int col = textureIndex % ATLAS_WIDTH;
        int row = textureIndex / ATLAS_WIDTH; 

        float uStart = col * colWidth;
        float vStart = row * rowHeight; 
        float uEnd = uStart + colWidth;
        float vEnd = vStart + rowHeight;

        // -------------------------------

        if (face == "FRONT") {
            float f[] = {
                x, y, z+1, uStart, vStart,  x+1, y, z+1, uEnd, vStart,  x+1, y+1, z+1, uEnd, vEnd,
                x+1, y+1, z+1, uEnd, vEnd,  x, y+1, z+1, uStart, vEnd,  x, y, z+1, uStart, vStart
            };
            v.insert(v.end(), std::begin(f), std::end(f));
        }
        else if (face == "BACK") {
            float f[] = {
                x+1, y, z, uStart, vStart,  x, y, z, uEnd, vStart,  x, y+1, z, uEnd, vEnd,
                x, y+1, z, uEnd, vEnd,  x+1, y+1, z, uStart, vEnd,  x+1, y, z, uStart, vStart
            };
            v.insert(v.end(), std::begin(f), std::end(f));
        }
        else if (face == "LEFT") {
            float f[] = {
                x, y, z, uStart, vStart,  x, y, z+1, uEnd, vStart,  x, y+1, z+1, uEnd, vEnd,
                x, y+1, z+1, uEnd, vEnd,  x, y+1, z, uStart, vEnd,  x, y, z, uStart, vStart
            };
            v.insert(v.end(), std::begin(f), std::end(f));
        }
        else if (face == "RIGHT") { 
            float f[] = {
                x+1, y, z+1, uStart, vStart,  x+1, y, z, uEnd, vStart,  x+1, y+1, z, uEnd, vEnd,
                x+1, y+1, z, uEnd, vEnd,  x+1, y+1, z+1, uStart, vEnd,  x+1, y, z+1, uStart, vStart
            };
            v.insert(v.end(), std::begin(f), std::end(f));
        }
        else if (face == "TOP") { 
            float f[] = {
                x, y+1, z+1, uStart, vStart,  x+1, y+1, z+1, uEnd, vStart,  x+1, y+1, z, uEnd, vEnd,
                x+1, y+1, z, uEnd, vEnd,  x, y+1, z, uStart, vEnd,  x, y+1, z+1, uStart, vStart
            };
            v.insert(v.end(), std::begin(f), std::end(f));
        }
        else if (face == "BOTTOM") { 
            // Correção da face de baixo (ordem dos vértices)
            float f[] = {
                x, y, z, uStart, vStart,      
                x+1, y, z, uEnd, vStart,      
                x+1, y, z+1, uEnd, vEnd,      

                x+1, y, z+1, uEnd, vEnd,      
                x, y, z+1, uStart, vEnd,      
                x, y, z, uStart, vStart       
            };
            v.insert(v.end(), std::begin(f), std::end(f));
        }

        data.vertices->insert(data.vertices->end(), v.begin(), v.end());
    }
};

#endif