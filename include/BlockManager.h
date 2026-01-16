#ifndef BLOCK_MANAGER_H
#define BLOCK_MANAGER_H

#include "Block.h"
#include <map>

class BlockManager {
public:
    static std::map<int, Block*> blocks;

    static void registerBlock(Block* block) {
        blocks[block->id] = block;
    }

    static Block* get(int id) {
        if (blocks.find(id) == blocks.end()) return blocks[0]; 
        return blocks[id];
    }

    // CORREÇÃO: Apenas a declaração aqui. Sem chaves { ... }
    static void init(); 
};

inline std::map<int, Block*> BlockManager::blocks;

#endif