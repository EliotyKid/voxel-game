cmake_minimum_required(VERSION 3.16)

project(Game LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

# Executável
add_executable(Game
    src/main.cpp
    src/glad.c
    src/Shader.cpp
    src/Chunk.cpp
    src/BlockManager.cpp
    src/Game.cpp
    src/Player.cpp
    src/Model.cpp
    src/Mesh.cpp
)

# Headers (glad / GLFW / KHR)
target_include_directories(Game PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

# Diretório das libs
target_link_directories(Game PRIVATE
    ${CMAKE_SOURCE_DIR}/lib
)

# GLFW (por causa do nome libglfw3dll.a)
target_link_libraries(Game PRIVATE
    glfw3dll
    opengl32
    gdi32
    user32
    assimp
)
