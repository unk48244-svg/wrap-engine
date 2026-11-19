#define TINYOBJLOADER_IMPLEMENTATION
#include <tiny_obj_loader.h>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <render/textures.h>

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

class window {
public:
    GLFWwindow* makeWindow(int SCR_WIDTH, int SCR_HEIGHT);
};

void InitUserInterface(GLFWwindow* window);
void ShutdownUserInterface();
void DrawPlane(GLFWwindow* w, int SCR_WIDTH, int SCR_HEIGHT);
void initCameraCallbacks(GLFWwindow* w, int SCR_WIDTH, int SCR_HEIGHT);

int SCR_WIDTH = 900;
int SCR_HEIGHT = 600;

bool InitOpenGL(GLFWwindow* w) {
    if (!w) {
        glfwTerminate();
        return false;
    }
    
    glfwMakeContextCurrent(w);
    
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        glfwTerminate();
        return false;
    }

    return true;
}

int main() {
    if (!glfwInit()) {
        return -1;
    }

    window winObj;                      
    GLFWwindow* w = winObj.makeWindow(SCR_WIDTH, SCR_HEIGHT);

    if (!InitOpenGL(w)) {
        return -1;
    }

    initCameraCallbacks(w, SCR_WIDTH, SCR_HEIGHT); 
    glfwSetFramebufferSizeCallback(w, framebuffer_size_callback);

    InitUserInterface(w);
    DrawPlane(w, SCR_WIDTH, SCR_HEIGHT);
    ShutdownUserInterface();

    textures::getInstance().cleanup();
    glfwTerminate(); 
    return 0;
}