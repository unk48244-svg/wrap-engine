
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cmath>

// FOV
float cameraFov = 60.0f;

// camera things
glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

float lastFrame = 0.0f;
float deltaTime = 0.0f;

bool firstMouse = true;
float pitch = 0.0f;
float yaw = -90.0f;
float lastX = 450.0f;
float lastY = 300.0f;

bool cursorActive = false;

void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    if (cursorActive) {
        firstMouse = true;
        return;
    }

    float xpos = (float)xposIn;
    float ypos = (float)yposIn;

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    if (pitch > 89.0f)
        pitch = 89.0f;
    if (pitch < -89.0f)
        pitch = -89.0f;

    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

    cameraFront = glm::normalize(front);
}

void initCameraCallbacks(GLFWwindow* w, int SCR_WIDTH, int SCR_HEIGHT) {
    lastX = SCR_WIDTH / 2.0f;
    lastY = SCR_HEIGHT / 2.0f;

    glfwSetInputMode(w, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    cursorActive = false;
    glfwSetCursorPosCallback(w, mouse_callback);

    lastFrame = (float)glfwGetTime();
}

void updateMove(GLFWwindow* w, unsigned int shaderProgram, GLint viewLoc, GLint projLoc) {

    int width, height;
    glfwGetFramebufferSize(w, &width, &height);

    float aspect = (height > 0) ? (float)width / (float)height : 1.0f;

    // Projection with adjustable FOV
    glm::mat4 projection = glm::perspective(
        glm::radians(cameraFov),
        aspect,
        0.1f,
        100.0f
    );

    float currentFrame = (float)glfwGetTime();
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;

    const float cameraSpeed = 3.0f * deltaTime;
    // keyboard input
    if (glfwGetKey(w, GLFW_KEY_W) == GLFW_PRESS)
        cameraPos += cameraSpeed * cameraFront;

    if (glfwGetKey(w, GLFW_KEY_S) == GLFW_PRESS)
        cameraPos -= cameraSpeed * cameraFront;

    if (glfwGetKey(w, GLFW_KEY_A) == GLFW_PRESS)
        cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;

    if (glfwGetKey(w, GLFW_KEY_D) == GLFW_PRESS)
        cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;

    if (glfwGetKey(w, GLFW_KEY_SPACE) == GLFW_PRESS)
        cameraPos += cameraUp * cameraSpeed;

    if (glfwGetKey(w, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        cameraPos -= cameraUp * cameraSpeed;

    static bool tabWasDown = false;
    bool tabDown = glfwGetKey(w, GLFW_KEY_TAB) == GLFW_PRESS;

    if (tabDown && !tabWasDown) {
        cursorActive = !cursorActive;

        glfwSetInputMode(
            w,
            GLFW_CURSOR,
            cursorActive ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_DISABLED
        );
    }

    tabWasDown = tabDown;

    glUseProgram(shaderProgram);

    glm::mat4 view = glm::lookAt(
        cameraPos,
        cameraPos + cameraFront,
        cameraUp
    );

    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
}