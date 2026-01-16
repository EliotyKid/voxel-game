#ifndef PLAYER_H
#define PLAYER_H

#include <glm/glm.hpp>
#include <glad/glad.h>
#include "Shader.h"
#include "Chunk.h"
#include "Model.h" 

class Player {
public:
    // Física
    glm::vec3 position;
    glm::vec3 velocity;
    glm::vec3 size;     // Hitbox (Largura, Altura, Profundidade)
    bool isGrounded;

    Player(glm::vec3 startPos);
    ~Player();

    void update(float deltaTime, Chunk* chunk);
    void move(glm::vec3 direction, float speed);
    void jump(float force);

    void draw(Shader* shader);

private:
    Model* model;

    // --- VARIÁVEIS PARA O CUBO DE RESERVA (DEBUG) ---
    // Se o modelo falhar, desenhamos isso
    unsigned int debugVAO, debugVBO;
    void initDebugMesh();
    void drawDebugMesh(Shader* shader);
    // ------------------------------------------------

    bool checkCollision(glm::vec3 newPos, Chunk* chunk);
};

#endif