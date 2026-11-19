#define STB_IMAGE_IMPLEMENTATION
#include <GL/glew.h>
#include "textures.h"
#include <stb_image/stb_image.h>

void textures::loadTexture(const std::string& filepath) {
    std::string id = std::filesystem::path(filepath).stem().string();

    if (database.find(id) != database.end()) return;

    int width, height, nrChannels;
    unsigned char* data = stbi_load(filepath.c_str(), &width, &height, &nrChannels, 0);

    if (data) {
        unsigned int textureID;
        glGenTextures(1, &textureID);
        glBindTexture(GL_TEXTURE_2D, textureID);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

        GLenum format = GL_RGB;
        if (nrChannels == 1)      format = GL_RED;
        else if (nrChannels == 3) format = GL_RGB;
        else if (nrChannels == 4) format = GL_RGBA;

        // для 1 и 3 каналов ширина может быть не кратна 4
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

        glGenerateMipmap(GL_TEXTURE_2D);

        stbi_image_free(data);
        database[id] = textureID;
    } else {
        std::cerr << "Failed to load texture: " << filepath << std::endl;
    }
}

unsigned int textures::getTexture(const std::string& id) {
    auto it = database.find(id);
    if (it != database.end()) {
        return it->second;
    }

    // нужной текстуры нет -> пробуем dbg
    auto dbg = database.find("dbg");
    if (dbg != database.end()) {
        return dbg->second;
    }

    return fallbackTexture;
}

void textures::cleanup() {
    for (auto& [id, textureID] : database) {
        glDeleteTextures(1, &textureID);
    }
    database.clear();

    if (fallbackTexture != 0) {
        glDeleteTextures(1, &fallbackTexture);
        fallbackTexture = 0;
    }
}

textures::~textures() {
    
}