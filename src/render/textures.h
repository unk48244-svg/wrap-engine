#pragma once
#include <map>
#include <string>
#include <filesystem>
#include <iostream>

class textures {
private:
    textures() {}

    void createFallbackTexture();
    unsigned int fallbackTexture = 0;

public:
    std::map<std::string, unsigned int> database;

    static textures& getInstance() {
        static textures instance;
        return instance;
    }

    textures(const textures&) = delete;
    void operator=(const textures&) = delete;

    void loadTexture(const std::string& filepath);
    unsigned int getTexture(const std::string& id);

    void cleanup();

    ~textures();
};