#include <GLFW/glfw3.h>

class window {
public:
    GLFWwindow* makeWindow(int SCR_WIDTH, int SCR_HEIGHT); 
};

GLFWwindow* window::makeWindow(int SCR_WIDTH, int SCR_HEIGHT) {
    GLFWwindow* w = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "survivor", NULL, NULL);
    glfwMakeContextCurrent(w);
    return w;
}
