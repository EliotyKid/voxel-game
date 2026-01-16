#ifndef CAMERA_H
#define CAMERA_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

// Direções padrão para facilitar
const float YAW         = -90.0f; // Começa olhando para o eixo Z negativo
const float PITCH       =  0.0f;
const float SPEED       =  2.5f;
const float SENSITIVITY =  0.1f;
const float ZOOM        =  45.0f;

class Camera
{
public:
    // Atributos da Câmera
    glm::vec3 Position;
    glm::vec3 Front;
    glm::vec3 Up;
    glm::vec3 Right;
    glm::vec3 WorldUp;

    // Ângulos de Euler
    float Yaw;
    float Pitch;

    // Opções da Câmera
    float MovementSpeed;
    float MouseSensitivity;
    float Zoom;

    // Construtor com vetores
    Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f), float yaw = YAW, float pitch = PITCH) 
        : Front(glm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(SPEED), MouseSensitivity(SENSITIVITY), Zoom(ZOOM)
    {
        Position = position;
        WorldUp = up;
        Yaw = yaw;
        Pitch = pitch;
        updateCameraVectors();
    }

    // Retorna a matriz de visualização (View Matrix) calculada com LookAt
    // É isso aqui que substitui a rotação manual do cubo!
    glm::mat4 GetViewMatrix()
    {
        return glm::lookAt(Position, Position + Front, Up);
    }

    // Processa entrada do teclado (WASD + Space/Shift)
    void ProcessKeyboard(int direction, float deltaTime)
    {
        float velocity = MovementSpeed * deltaTime;
        
        if (direction == 0) // FRENTE
            Position += Front * velocity;
        if (direction == 1) // TRÁS
            Position -= Front * velocity;
        if (direction == 2) // ESQUERDA
            Position -= Right * velocity;
        if (direction == 3) // DIREITA
            Position += Right * velocity;
            
        // NOVOS COMANDOS
        if (direction == 4) // SUBIR (ESPAÇO)
            Position += WorldUp * velocity; // Usa WorldUp para subir reto no eixo Y
        if (direction == 5) // DESCER (SHIFT)
            Position -= WorldUp * velocity;
    }

    // Processa movimento do mouse
    void ProcessMouseMovement(float xoffset, float yoffset, bool constrainPitch = true)
    {
        xoffset *= MouseSensitivity;
        yoffset *= MouseSensitivity;

        Yaw   += xoffset;
        Pitch += yoffset;

        // Evitar que a câmera dê uma cambalhota (flip) se olhar muito pra cima/baixo
        if (constrainPitch)
        {
            if (Pitch > 89.0f)
                Pitch = 89.0f;
            if (Pitch < -89.0f)
                Pitch = -89.0f;
        }

        // Atualiza os vetores Front, Right e Up usando os novos ângulos
        updateCameraVectors();
    }

private:
    // Calcula o vetor "Front" a partir dos ângulos (Matemática trigonométrica)
    void updateCameraVectors()
    {
        glm::vec3 front;
        front.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        front.y = sin(glm::radians(Pitch));
        front.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        Front = glm::normalize(front);
        
        // Recalcula Right e Up
        Right = glm::normalize(glm::cross(Front, WorldUp)); 
        Up    = glm::normalize(glm::cross(Right, Front));
    }
};
#endif