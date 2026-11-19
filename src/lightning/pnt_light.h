#pragma once

#include <glm/glm.hpp>

struct point_light
{
    glm::vec3 position = glm::vec3(0.0f, 3.0f, 0.0f);
    glm::vec3 color = glm::vec3(1.0f, 0.95f, 0.85f);

    float intensity = 1.0f;
    float radius = 10.0f;

    bool enabled = true;
};

extern point_light scenePointLight;