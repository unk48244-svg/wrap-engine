#include <GL/glew.h>
#include <iostream>
#include <fstream>
#include <sstream>

float verticesArray[] = {
    // positions            // colors               // texture coords
    -0.5f,  0.5f,  0.5f,    0.0f, 0.0f, 0.0f,       0.0f, 0.0f, // 0: left top front
    -0.5f, -0.5f,  0.5f,    0.0f, 0.0f, 0.0f,       0.0f, 1.0f, // 1: left bottom front
     0.5f, -0.5f,  0.5f,    0.0f, 0.0f, 0.0f,       1.0f, 1.0f, // 2: right bottom front
     0.5f,  0.5f,  0.5f,    0.0f, 0.0f, 0.0f,       1.0f, 0.0f, // 3: right top front

    -0.5f,  0.5f, -0.5f,    0.0f, 0.0f, 0.0f,       0.0f, 0.0f, // 4: left top back
    -0.5f, -0.5f, -0.5f,    0.0f, 0.0f, 0.0f,       0.0f, 1.0f, // 5: left bottom back
     0.5f, -0.5f, -0.5f,    0.0f, 0.0f, 0.0f,       1.0f, 1.0f, // 6: right bottom back
     0.5f,  0.5f, -0.5f,    0.0f, 0.0f, 0.0f,       1.0f, 0.0f  // 7: right top back
};

struct Box {
    float x, y;      // Позиция (левый верхний или центр)
    float width;     // Ширина
    float height;    // Высота
};

// Функция проверки пересечения двух прямоугольников (AABB)
bool CheckCollisionAABB(const Box& a, const Box& b) {
    // Пересечение по оси X
    bool collisionX = a.x + a.width >= b.x && b.x + b.width >= a.x;
    
    // Пересечение по оси Y
    bool collisionY = a.y + a.height >= b.y && b.y + b.height >= a.y;
    
    // Коллизия есть, если есть пересечение и по X, и по Y
    return collisionX && collisionY;
}

void vertices(unsigned int& VAO, unsigned int& VBO, unsigned int& EBO) {
    unsigned int indices[] = {
        0, 1, 2,    4, 6, 5,    4, 5, 1,    3, 2, 6,    4, 0, 3,    1, 5, 6,
        0, 2, 3,    4, 7, 6,    4, 1, 0,    3, 6, 7,    4, 3, 7,    1, 6, 2
    };

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesArray), verticesArray, GL_STATIC_DRAW);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // position attribute (location = 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // color attribute (location = 1)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // texture coords attribute (location = 2)
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
}

void shaders(unsigned int& shaderProgram) {
    std::string vertexCode;
    std::string fragmentCode;
    std::ifstream vShaderFile;
    std::ifstream fShaderFile;

    vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    // read shaders
    try
    {
        vShaderFile.open("src/shaders/vertex.vs");
        fShaderFile.open("src/shaders/fragment.fs");
        std::stringstream vShaderStream, fShaderStream;

        vShaderStream << vShaderFile.rdbuf();
        fShaderStream << fShaderFile.rdbuf();

        vShaderFile.close();
        fShaderFile.close();

        vertexCode = vShaderStream.str();
        fragmentCode = fShaderStream.str();
    } // if failed
    catch (std::ifstream::failure& e)
    {
        std::cout << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ" << std::endl;
    }
    const char* vShaderCode = vertexCode.c_str();
    const char* fShaderCode = fragmentCode.c_str();

    // compile vertex
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    int success;
    char infoLog[512];
    glShaderSource(vertexShader, 1, &vShaderCode, NULL);
    glCompileShader(vertexShader);

    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    // compile fragment
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fShaderCode, NULL);
    glCompileShader(fragmentShader);

    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    // Линовка шейдерной программы
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success)
    {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}