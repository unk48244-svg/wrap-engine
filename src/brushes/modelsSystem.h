#pragma once

#include <tiny_obj_loader.h>
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <iostream>
#include <vector>
#include <string>

struct ModelVertex {
    glm::vec3 position;
    glm::vec3 color;
    glm::vec2 texCoord;
};

struct Mesh {
    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;
    std::string warn, err; 
    GLuint VAO = 0;
    GLuint VBO = 0;
    GLsizei vertexCount = 0;
};

inline Mesh loadModel(const std::string& filepath) {
    Mesh test;

    // Визначаємо папку, де лежить модель (наприклад, "assets/models/")
    std::string baseDir = "";
    size_t lastSlash = filepath.find_last_of("/\\");
    if (lastSlash != std::string::npos) {
        baseDir = filepath.substr(0, lastSlash + 1);
    }

    // Передаємо baseDir для пошуку Hammer.mtl поруч із Hammer.obj
    bool ret = tinyobj::LoadObj(
        &test.attrib,
        &test.shapes,
        &test.materials,
        &test.warn,
        &test.err,
        filepath.c_str(),
        baseDir.c_str()
    );

    if (!ret) {
        return test;
    }

    std::vector<ModelVertex> vertices;

    for (const auto& shape : test.shapes) {
        for (const auto& index : shape.mesh.indices) {
            ModelVertex vertex{};

            // location = 0: Позиция
            vertex.position = {
                test.attrib.vertices[3 * index.vertex_index + 0],
                test.attrib.vertices[3 * index.vertex_index + 1],
                test.attrib.vertices[3 * index.vertex_index + 2]
            };

            // location = 1: Цвет
            if (!test.attrib.colors.empty()) {
                vertex.color = {
                    test.attrib.colors[3 * index.vertex_index + 0],
                    test.attrib.colors[3 * index.vertex_index + 1],
                    test.attrib.colors[3 * index.vertex_index + 2]
                };
            } else {
                vertex.color = glm::vec3(0.0f, 0.0f, 0.0f);
            }

            // location = 2: Текстурные координаты (переворачиваем Y для Blender / .obj)
            if (index.texcoord_index >= 0) {
                vertex.texCoord = {
                    test.attrib.texcoords[2 * index.texcoord_index + 0],
                    1.0f - test.attrib.texcoords[2 * index.texcoord_index + 1]
                };
            }

            vertices.push_back(vertex);
        }
    }

    test.vertexCount = static_cast<GLsizei>(vertices.size());

    glGenVertexArrays(1, &test.VAO);
    glGenBuffers(1, &test.VBO);

    glBindVertexArray(test.VAO);
    glBindBuffer(GL_ARRAY_BUFFER, test.VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(ModelVertex), vertices.data(), GL_STATIC_DRAW);

    // location = 0: position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(ModelVertex), (void*)offsetof(ModelVertex, position));

    // location = 1: color
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(ModelVertex), (void*)offsetof(ModelVertex, color));

    // location = 2: texCoord
    //FIXME: texture tiling or coords is wrong
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(ModelVertex), (void*)offsetof(ModelVertex, texCoord));

    glBindVertexArray(0);

    return test;
}