#include "Player.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <cmath>
#include <algorithm> 

Player::Player(glm::vec3 startPos) {
    // 1. Configuração Inicial
    position = startPos;
    velocity = glm::vec3(0.0f);
    
    // Tamanho da CAIXA DE COLISÃO
    size = glm::vec3(0.6f, 1.8f, 0.6f); 
    
    isGrounded = false;

    // Inicializa variáveis de debug
    debugVAO = 0;
    debugVBO = 0;

    // 2. Carregar o Modelo 3D
    // O 'try-catch' não é estritamente necessário se o Model tratar erros internamente,
    // mas o new Model deve ser seguro.
    model = new Model("../models/player.glb");

    // 3. SEMPRE inicializa o cubo de reserva
    // Assim, se o model falhar, temos o que desenhar
    initDebugMesh();
}

Player::~Player() {
    if (model) delete model;
    
    if (debugVAO) {
        glDeleteVertexArrays(1, &debugVAO);
        glDeleteBuffers(1, &debugVBO);
    }
}

// ================= FÍSICA E COLISÃO (AABB) =================

bool Player::checkCollision(glm::vec3 pos, Chunk* chunk) {
    float minX = pos.x - size.x / 2.0f;
    float maxX = pos.x + size.x / 2.0f;
    float minY = pos.y; 
    float maxY = pos.y + size.y;
    float minZ = pos.z - size.z / 2.0f;
    float maxZ = pos.z + size.z / 2.0f;

    for (int x = floor(minX); x <= floor(maxX); x++) {
        for (int y = floor(minY); y < floor(maxY); y++) { 
            for (int z = floor(minZ); z <= floor(maxZ); z++) {
                if (chunk->hasBlock(x, y, z)) {
                    return true;
                }
            }
        }
    }
    return false;
}

void Player::update(float deltaTime, Chunk* chunk) {
    // ... código de gravidade ...

    // DEBUG: Imprime a posição a cada 60 frames (aprox) para não spammar
    static int frameCounter = 0;
    if (frameCounter++ > 60) {
        std::cout << "Player Pos: " << position.x << ", " << position.y << ", " << position.z 
                  << " | No Chao: " << (isGrounded ? "SIM" : "NAO") << std::endl;
        frameCounter = 0;
    }
    // 1. GRAVIDADE
    velocity.y -= 25.0f * deltaTime;
    if (velocity.y < -30.0f) velocity.y = -30.0f;

    // 2. MOVIMENTO X
    position.x += velocity.x * deltaTime;
    if (checkCollision(position, chunk)) {
        position.x -= velocity.x * deltaTime;
        velocity.x = 0;
    }

    // 3. MOVIMENTO Z
    position.z += velocity.z * deltaTime;
    if (checkCollision(position, chunk)) {
        position.z -= velocity.z * deltaTime;
        velocity.z = 0;
    }

    // 4. MOVIMENTO Y
    position.y += velocity.y * deltaTime;
    if (checkCollision(position, chunk)) {
        position.y -= velocity.y * deltaTime;
        if (velocity.y < 0) isGrounded = true;
        velocity.y = 0;
    } else {
        isGrounded = false;
    }

    // 5. ATRITO
    float friction = 10.0f * deltaTime;
    if (velocity.x > 0) velocity.x = std::max(0.0f, velocity.x - friction);
    else if (velocity.x < 0) velocity.x = std::min(0.0f, velocity.x + friction);
    
    if (velocity.z > 0) velocity.z = std::max(0.0f, velocity.z - friction);
    else if (velocity.z < 0) velocity.z = std::min(0.0f, velocity.z + friction);
}

void Player::move(glm::vec3 direction, float speed) {
    velocity.x = direction.x * speed;
    velocity.z = direction.z * speed;
}

void Player::jump(float force) {
    if (isGrounded) {
        velocity.y = force;
        isGrounded = false;
    }
}

// ================= RENDERIZAÇÃO =================

void Player::draw(Shader* shader) {
    if (model) {
        glm::mat4 modelMat = glm::mat4(1.0f);
        modelMat = glm::translate(modelMat, position);
        modelMat = glm::scale(modelMat, glm::vec3(1.0f)); 
        shader->setMat4("model", modelMat);
        
        // Passa a função Draw para o Model do Assimp
        model->Draw(shader);
    }
    // Debug
    drawDebugMesh(shader);
}

// --- Funções do Cubo de Reserva ---

void Player::drawDebugMesh(Shader* shader) {
    glm::mat4 model = glm::mat4(1.0f);
    // Ajusta para o cubo ficar na posição da física (Pé no chão)
    // Somamos size.y/2.0f no Y porque o cubo debug é centrado em 0,0,0
    model = glm::translate(model, position + glm::vec3(0.0f, size.y / 2.0f, 0.0f));
    model = glm::scale(model, size);
    
    shader->setMat4("model", model);
    
    glBindVertexArray(debugVAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);
}

void Player::initDebugMesh() {
    // Cubo unitário (1x1x1) centrado na origem
    float vertices[] = {
        // Pos(x,y,z)        // UV(u,v)
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,

        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,

        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f
    };

    glGenVertexArrays(1, &debugVAO);
    glGenBuffers(1, &debugVBO);
    glBindVertexArray(debugVAO);
    glBindBuffer(GL_ARRAY_BUFFER, debugVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    
    // Atrib 0: Posição
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // Atrib 1: UV
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}