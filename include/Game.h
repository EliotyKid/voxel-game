#ifndef GAME_H
#define GAME_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <string>

#include "Shader.h"
#include "Chunk.h"

#include "Player.h"

class Game {
public:
    // Construtor e Destrutor
    Game(const char* title, int width, int height);
    ~Game();

    // Ciclo de Vida do Jogo
    void init();    // Carrega janelas, opengl, texturas
    void run();     // O loop principal (while)
    void clean();   // Limpa memória ao fechar

private:
    // Funções internas do Loop
    void update();      // Lógica, Input, Matemática
    void render();      // Desenho OpenGL
    void handleInput(); // Processa teclado e mouse
    
    // Lógica do Raycast (quebrar blocos)
    void raycast(bool isBreaking);

    // --- Variáveis do Sistema ---
    GLFWwindow* window;
    int width, height;
    const char* title;
    bool isRunning;

    // --- Recursos ---
    Shader* shader;
    Chunk* chunk;
    unsigned int textureID;

    // --- Controle de Tempo ---
    float deltaTime;
    float lastFrame;

    // --- Câmera Isométrica ---
    glm::vec3 cameraTarget;
    glm::vec3 cameraOffset;
    float cameraAngle;
    float cameraDistance;
    float cameraHeight;
    float viewSize; // Zoom

    // --- Matrizes (Calculadas no update) ---
    glm::mat4 viewMatrix;
    glm::mat4 projectionMatrix;

    // --- Estado de Input ---
    bool mouseLeftPressed;
    bool mouseRightPressed;
    bool f3Pressed;
    bool isWireframe;

    // --- Player ---
    Player* player;
};

#endif