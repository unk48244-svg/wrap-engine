#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "render/textures.h"

extern float verticesArray[];

void processInput(GLFWwindow* window);
void vertices(unsigned int& VAO, unsigned int& VBO, unsigned int& EBO);
void shaders(unsigned int& shaderProgram);
void OnStart();
void updateMove(GLFWwindow* w, unsigned int shaderProgram, GLint viewLoc, GLint projLoc);
void runRenderLoop(GLFWwindow* w, unsigned int VAO, unsigned int VBO, unsigned int EBO, unsigned int shaderProgram, GLint modelLoc, GLint viewLoc, GLint projLoc);

void loadTexture(unsigned int& texture) {
    textures::getInstance().loadTexture("assets/textures/dbg.png");
    textures::getInstance().loadTexture("assets/textures/checker.png");
    textures::getInstance().loadTexture("assets/textures/lol.png");
    textures::getInstance().loadTexture("assets/textures/btw.png");
    textures::getInstance().loadTexture("assets/textures/wood.png");
    textures::getInstance().loadTexture("assets/textures/test.png");
    textures::getInstance().loadTexture("assets/textures/snow.png");
    textures::getInstance().loadTexture("assets/textures/green.png");
    textures::getInstance().loadTexture("assets/textures/blue.png");
    textures::getInstance().loadTexture("assets/textures/red.png");
    textures::getInstance().loadTexture("assets/textures/yellow.png");
    textures::getInstance().loadTexture("assets/textures/brick.png");
    textures::getInstance().loadTexture("assets/models/Hammer.png");
    texture = textures::getInstance().getTexture("lol"); 
}

void DrawPlane(GLFWwindow* w, int width, int height) {
    unsigned int VAO = 0, VBO = 0, EBO = 0;
    unsigned int texture = 0, shaderProgram = 0;

    loadTexture(texture);
    vertices(VAO, VBO, EBO);
    shaders(shaderProgram);

    GLint modelLoc = glGetUniformLocation(shaderProgram, "model");
    GLint viewLoc  = glGetUniformLocation(shaderProgram, "view");
    GLint projLoc  = glGetUniformLocation(shaderProgram, "projection");

    runRenderLoop(w, VAO, VBO, EBO, shaderProgram, modelLoc, viewLoc, projLoc);

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteProgram(shaderProgram);
}