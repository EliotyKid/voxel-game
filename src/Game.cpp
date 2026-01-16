#include "Game.h"
#include "BlockManager.h"
#include <iostream>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Não defina STB_IMAGE_IMPLEMENTATION aqui se já estiver no Model.cpp
#include "stb_image.h"

// Variável global para este arquivo (já que não colocamos no Game.h ainda)
Shader* playerShader = nullptr;

Game::Game(const char* title, int width, int height) 
    : title(title), width(width), height(height), isRunning(false)
{
    deltaTime = 0.0f;
    lastFrame = 0.0f;

    cameraTarget = glm::vec3(8.0f, 4.0f, 8.0f);
    cameraAngle = 0.785f; 
    cameraDistance = 10.0f;
    cameraHeight = 15.0f;
    viewSize = 10.0f;

    mouseLeftPressed = false;
    mouseRightPressed = false;
    f3Pressed = false;
    isWireframe = false;

    window = nullptr;
    shader = nullptr;
    chunk = nullptr;
    player = nullptr; // Importante inicializar com null
}

Game::~Game() {
    clean();
}

void Game::init() {
    std::cout << "[DEBUG] 1. Iniciando GLFW..." << std::endl;

    if (!glfwInit()) {
        std::cerr << "Falha ao iniciar GLFW" << std::endl;
        exit(-1);
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    std::cout << "[DEBUG] 2. Criando Janela..." << std::endl;
    window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!window) {
        std::cerr << "Falha ao criar janela" << std::endl;
        glfwTerminate();
        exit(-1);
    }
    glfwMakeContextCurrent(window);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

    std::cout << "[DEBUG] 3. Carregando GLAD..." << std::endl;
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Falha ao carregar GLAD" << std::endl;
        exit(-1);
    }

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    BlockManager::init();

    // --- CARREGANDO SHADERS ---
    std::cout << "[DEBUG] 4. Carregando Shaders..." << std::endl;
    
    // Shader de Blocos
    shader = new Shader("../shaders/block.vert", "../shaders/block.frag");
    
    // Shader do Player (PBR)
    // Se der erro, verifique se a pasta shaders está em build/shaders ou na raiz
    playerShader = new Shader("../shaders/pbr.vert", "../shaders/pbr.frag");

    // --- CARREGANDO PLAYER (ASSIMP) ---
    std::cout << "[DEBUG] 5. Carregando Modelo do Player..." << std::endl;
    
    // Spawna alto para não cair no void imediatamente
    player = new Player(glm::vec3(8.0f, 10.0f, 8.0f));

    // --- CARREGANDO CHUNK ---
    std::cout << "[DEBUG] 6. Gerando Chunk..." << std::endl;
    chunk = new Chunk();

    // Texturas (Blocos)
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    
    stbi_set_flip_vertically_on_load(true);
    int w, h, ch;
    // Ajuste o caminho da textura se necessário
    unsigned char* data = stbi_load("../textures/block.png", &w, &h, &ch, 0);
    if (data) {
        GLenum format = (ch == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, format, w, h, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        std::cerr << "Erro ao carregar textura do bloco!" << std::endl;
    }
    stbi_image_free(data);

    isRunning = true;
    std::cout << "[DEBUG] 7. Inicializacao Concluida! Entrando no loop..." << std::endl;
}

void Game::run() {
    init(); 

    while (!glfwWindowShouldClose(window) && isRunning) {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        update();
        render();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    clean();
}

void Game::update() {
    if (player) {
        player->update(deltaTime, chunk);
        cameraTarget = player->position; 
    }

    float camX = sin(cameraAngle) * cameraDistance;
    float camZ = cos(cameraAngle) * cameraDistance;
    cameraOffset = glm::vec3(camX, cameraHeight, camZ);

    glm::vec3 cameraPos = cameraTarget + cameraOffset;
    viewMatrix = glm::lookAt(cameraPos, cameraTarget, glm::vec3(0.0f, 1.0f, 0.0f));

    float aspectRatio = (float)width / (float)height;
    projectionMatrix = glm::ortho(
        -viewSize * aspectRatio, viewSize * aspectRatio, 
        -viewSize, viewSize, 
        0.1f, 100.0f
    );

    handleInput();
}

void Game::handleInput() {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) isRunning = false;
    if (!player) return; // Segurança

    float moveSpeed = 6.0f; 
    float jumpForce = 8.0f; 

    bool isShiftHeld = (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS);

    if (isShiftHeld) {
        float rotSpeed = 2.0f * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) cameraAngle -= rotSpeed;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) cameraAngle += rotSpeed;
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) cameraDistance -= 10.0f * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) cameraDistance += 10.0f * deltaTime;
        player->move(glm::vec3(0.0f), 0);
    } else {
        float s = sin(cameraAngle);
        float c = cos(cameraAngle);
        glm::vec3 forwardDir(-s, 0.0f, -c); 
        glm::vec3 rightDir(c, 0.0f, -s);

        glm::vec3 moveDir(0.0f);
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) moveDir += forwardDir;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) moveDir -= forwardDir;
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) moveDir -= rightDir;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) moveDir += rightDir;

        if (glm::length(moveDir) > 0) moveDir = glm::normalize(moveDir);
        player->move(moveDir, moveSpeed);

        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
            player->jump(jumpForce);
        }
    }

    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) viewSize += 10.0f * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) viewSize -= 10.0f * deltaTime;

    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
        if (!mouseLeftPressed) {
            raycast(true); 
            mouseLeftPressed = true;
        }
    } else {
        mouseLeftPressed = false;
    }

    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS) {
        if (!mouseRightPressed) {
            raycast(false); 
            mouseRightPressed = true;
        }
    } else {
        mouseRightPressed = false;
    }
}

void Game::render() {
    // Limpa a tela
    glClearColor(0.2f, 0.5f, 0.9f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // --- 1. RENDERIZA BLOCOS (Chunk) ---
    if (shader && chunk) {
        shader->use();
        
        // Garante que o OpenGL desenhe todas as faces dos blocos
        glDisable(GL_CULL_FACE); 

        // Envia as matrizes para o shader de blocos
        glm::mat4 model = glm::mat4(1.0f);
        glUniformMatrix4fv(glGetUniformLocation(shader->ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(glGetUniformLocation(shader->ID, "view"), 1, GL_FALSE, glm::value_ptr(viewMatrix));
        glUniformMatrix4fv(glGetUniformLocation(shader->ID, "projection"), 1, GL_FALSE, glm::value_ptr(projectionMatrix));

        // Ativa a textura dos blocos
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textureID);
        
        chunk->draw();
    }

    // --- 2. RENDERIZA O JOGADOR (PBR) ---
    if (player && playerShader) {
        playerShader->use();
        
        // Reativa o Culling para o modelo 3D (opcional, mas bom para performance)
        glEnable(GL_CULL_FACE);

        // --- MATRIZES ---
        playerShader->setMat4("projection", projectionMatrix);
        playerShader->setMat4("view", viewMatrix);
        
        // --- ILUMINAÇÃO (ISSO ESTAVA FALTANDO!) ---
        // Sem isso, a luz é 0,0,0 e o boneco fica preto.
        
        // 1. Cor da Luz (Branco)
        playerShader->setVec3("lightColor", glm::vec3(1.0f, 1.0f, 1.0f)); 
        
        // 2. Posição da Luz (Luz do Sol vindo de cima)
        playerShader->setVec3("lightPos", glm::vec3(8.0f, 30.0f, 8.0f)); 

        // 3. Posição da Câmera (Para calcular o brilho/reflexo)
        // Recalculamos aqui pois a variável cameraPos é local do update
        glm::vec3 cameraPos = cameraTarget + cameraOffset;
        playerShader->setVec3("camPos", cameraPos);

        player->draw(playerShader);
    }
}

void Game::raycast(bool isBreaking) {
    if (!chunk) return;
    
    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);

    glm::vec4 viewport(0.0f, 0.0f, (float)width, (float)height);
    glm::vec3 winPos(xpos, height - ypos, 0.0f); 
    glm::vec3 rayOrigin = glm::unProject(winPos, viewMatrix, projectionMatrix, viewport);

    glm::vec3 cameraPos = cameraTarget + cameraOffset;
    glm::vec3 rayDir = glm::normalize(cameraTarget - cameraPos);

    float step = 0.1f;    
    float maxDist = 100.0f; 

    glm::vec3 currentPos = rayOrigin;
    glm::vec3 lastEmptyPos = currentPos; 

    for (float d = 0; d < maxDist; d += step) {
        currentPos += rayDir * step;

        int x = (int)floor(currentPos.x);
        int y = (int)floor(currentPos.y);
        int z = (int)floor(currentPos.z);

        if (chunk->hasBlock(x, y, z)) {
            if (isBreaking) {
                chunk->setBlock(x, y, z, 0); 
            } else {
                int px = (int)floor(lastEmptyPos.x);
                int py = (int)floor(lastEmptyPos.y);
                int pz = (int)floor(lastEmptyPos.z);
                chunk->setBlock(px, py, pz, 1); 
            }
            return; 
        }
        lastEmptyPos = currentPos;
    }
}

void Game::clean() {
    if (chunk) { delete chunk; chunk = nullptr; }
    if (shader) { delete shader; shader = nullptr; }
    
    // Limpa o playerShader também
    if (playerShader) { delete playerShader; playerShader = nullptr; }

    if (player) { delete player; player = nullptr; }

    glfwTerminate();
    std::cout << "[Game] Limpeza concluida." << std::endl;
}