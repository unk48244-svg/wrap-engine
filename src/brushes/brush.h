#include "string"

struct brush
{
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

    float x, y;      // Позиция (левый верхний или центр)
    float width;     // Ширина
    float height;    // Высота

    string textureName;
};
