#include "brushes/modelsSystem.h"

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "render/textures.h"
#include "lightning/env_light.h"
#include "lightning/pnt_light.h"
#include "debugConsole.h"

#include <string>

extern float verticesArray[];

extern float g_EnvironmentIntensity;
extern float g_LightIntensity;
extern float g_LightColor[3];
extern float g_LightDirection[3];

extern char g_TextureBuffer[256];
extern bool g_RotateCube;

// Данные модели из DrawUI.cpp
extern char g_ModelTextureBuffer[256];
extern glm::vec3 g_ModelPosition;
extern float g_ModelScale;
extern Mesh g_CustomModel;
extern bool g_ShowCustomModel;

// Консоль (g_Console.Draw() вызывается внутри Start() в DrawUI.cpp)
Console g_Console;

void processInput(GLFWwindow* window);
void Start();

void updateMove(
    GLFWwindow* w,
    unsigned int shaderProgram,
    GLint viewLoc,
    GLint projLoc
);

void runRenderLoop(
    GLFWwindow* w,
    unsigned int VAO,
    unsigned int VBO,
    unsigned int EBO,
    unsigned int shaderProgram,
    GLint modelLoc,
    GLint viewLoc,
    GLint projLoc
) {
    glEnable(GL_DEPTH_TEST);

    GLint envLoc = glGetUniformLocation(shaderProgram, "environmentColor");
    GLint lightDirLoc = glGetUniformLocation(shaderProgram, "lightDirection");
    GLint lightColorLoc = glGetUniformLocation(shaderProgram, "lightColor");
    GLint lightIntensityLoc = glGetUniformLocation(shaderProgram, "lightIntensity");
    GLint texLoc = glGetUniformLocation(shaderProgram, "ourTexture");

    // Команды консоли
    g_Console.commands["rotate"] = [](Console& c, const Console::Args&) {
        g_RotateCube = !g_RotateCube;
        c.Log("rotate: %s", g_RotateCube ? "on" : "off");
    };

    // Позиции кубов
    glm::vec3 cubePositions[] = {
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(2.0f, 0.0f, 0.0f),
        glm::vec3(-2.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, 0.0f, 2.0f),
        glm::vec3(0.0f, 0.0f, -2.0f),
        glm::vec3(0.0f, 2.0f, 0.0f)
    };

    // Размеры кубов
    glm::vec3 cubeScales[] = {
        glm::vec3(1.0f),
        glm::vec3(0.7f),
        glm::vec3(1.3f),
        glm::vec3(0.5f),
        glm::vec3(0.9f),
        glm::vec3(0.6f)
    };

    while (!glfwWindowShouldClose(w)) {

        processInput(w);

        glClearColor(0.15f, 0.15f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);

        // Point Light
        glUniform3fv(
            glGetUniformLocation(shaderProgram, "pointLightPosition"),
            1,
            glm::value_ptr(scenePointLight.position)
        );

        glUniform3fv(
            glGetUniformLocation(shaderProgram, "pointLightColor"),
            1,
            glm::value_ptr(scenePointLight.color)
        );

        glUniform1f(
            glGetUniformLocation(shaderProgram, "pointLightIntensity"),
            scenePointLight.intensity
        );

        glUniform1f(
            glGetUniformLocation(shaderProgram, "pointLightRadius"),
            scenePointLight.radius
        );

        glUniform1i(
            glGetUniformLocation(shaderProgram, "pointLightEnabled"),
            scenePointLight.enabled
        );

        glUniform3fv(
            glGetUniformLocation(shaderProgram, "lightPosition"),
            1,
            glm::value_ptr(sceneLight.position)
        );

        glUniform3fv(
            glGetUniformLocation(shaderProgram, "lightColor"),
            1,
            glm::value_ptr(sceneLight.color)
        );

        glUniform1f(
            glGetUniformLocation(shaderProgram, "lightIntensity"),
            sceneLight.intensity
        );

        glUniform1f(
            glGetUniformLocation(shaderProgram, "lightRadius"),
            sceneLight.radius
        );

        glUniform1i(
            glGetUniformLocation(shaderProgram, "lightEnabled"),
            sceneLight.enabled
        );

        // Освещение из ImGui
        glm::vec3 environmentColor(g_EnvironmentIntensity);

        glm::vec3 lightColor(
            g_LightColor[0],
            g_LightColor[1],
            g_LightColor[2]
        );

        glm::vec3 lightDirection(
            g_LightDirection[0],
            g_LightDirection[1],
            g_LightDirection[2]
        );

        glUniform3fv(envLoc, 1, glm::value_ptr(environmentColor));
        glUniform3fv(lightColorLoc, 1, glm::value_ptr(lightColor));
        glUniform3fv(lightDirLoc, 1, glm::value_ptr(lightDirection));
        glUniform1f(lightIntensityLoc, g_LightIntensity);

        // Текстура кубов
        std::string textureName = g_TextureBuffer;

        unsigned int currentTextureID =
            textures::getInstance().getTexture(textureName);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, currentTextureID);
        glUniform1i(texLoc, 0);

        // Камера
        updateMove(w, shaderProgram, viewLoc, projLoc);

        float timeValue = (float)glfwGetTime();

        // Отрисовка кубов
        glBindVertexArray(VAO);

        for (int i = 0; i < 6; i++) {

            glm::mat4 model = glm::mat4(1.0f);

            model = glm::translate(model, cubePositions[i]);

            if (g_RotateCube) {
                model = glm::rotate(
                    model,
                    timeValue * glm::radians(50.0f),
                    glm::vec3(0.5f, 1.0f, 0.0f)
                );
            }

            model = glm::scale(model, cubeScales[i]);

            glUniformMatrix4fv(
                modelLoc,
                1,
                GL_FALSE,
                glm::value_ptr(model)
            );

            glDrawElements(
                GL_TRIANGLES,
                36,
                GL_UNSIGNED_INT,
                0
            );
        }

        // Отрисовка загруженной .OBJ модели
        if (g_ShowCustomModel && g_CustomModel.VAO != 0 && g_CustomModel.vertexCount > 0) {
            unsigned int modelTexID =
                textures::getInstance().getTexture(std::string(g_ModelTextureBuffer));

            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, modelTexID);
            glUniform1i(texLoc, 0);

            glm::mat4 customModelMat = glm::mat4(1.0f);
            customModelMat = glm::translate(customModelMat, g_ModelPosition);

            if (g_RotateCube) {
                customModelMat = glm::rotate(
                    customModelMat,
                    timeValue * glm::radians(50.0f),
                    glm::vec3(0.0f, 1.0f, 0.0f)
                );
            }

            customModelMat = glm::scale(customModelMat, glm::vec3(g_ModelScale));

            glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(customModelMat));

            glBindVertexArray(g_CustomModel.VAO);
            glDrawArrays(GL_TRIANGLES, 0, g_CustomModel.vertexCount);
            glBindVertexArray(0);
        }

        // ImGui
        Start();

        // Обновление вершин
        glBindBuffer(GL_ARRAY_BUFFER, VBO);

        glBufferSubData(
            GL_ARRAY_BUFFER,
            0,
            sizeof(float) * 64,
            verticesArray
        );

        glBindBuffer(GL_ARRAY_BUFFER, 0);

        glfwSwapBuffers(w);
        glfwPollEvents();
    }
}