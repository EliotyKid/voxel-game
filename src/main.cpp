#include "Game.h"


int main() {
    // Cria o jogo (instância)
    Game game("Voxel Engine - Refactored", 1280, 720);
    
    // Roda o loop principal
    game.run();

    return 0;
}