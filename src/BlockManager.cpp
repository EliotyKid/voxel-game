#include "BlockManager.h"
#include "CustomBlocks.h" 

void BlockManager::init() {
    // ... (Air) ...

    // ID 1 = Pedra Escura (Textura 0)
    registerBlock(new BlockCube(1, "Stone", 0));

    // ID 2 = Terra/Pedra Cinza (Textura 1)
    registerBlock(new BlockCube(2, "Dirt", 1));

    // ID 3 = Grama (Usa a lógica do CustomBlocks)
    registerBlock(new BlockGrass(3)); 
    
    // Opcional: ID 4 = Areia (Textura 2)
    registerBlock(new BlockSand(4, 2));
}