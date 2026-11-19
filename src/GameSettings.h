#pragma once
// Saves / loads the ImGui settings (light, camera, texture, ...) to a text file.
// The editor saves it (Build Game button and on exit), the game loads it at start.
// File format: one "key=value" per line.
#include <cstdio>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>

#include <glm/glm.hpp>
#include "lightning/pnt_light.h"

// defined in DrawUI.cpp (editor) or game_stubs.cpp (game)
extern char  g_TextureBuffer[256];
extern bool  g_RotateCube;
extern float g_EnvironmentIntensity;
extern float g_LightIntensity;
extern float g_LightColor[3];
extern float g_LightDirection[3];
extern float cameraFov;

inline const char* GameSettingsPath() { return "game_settings.txt"; }

inline bool SaveGameSettings(const char* path = GameSettingsPath())
{
    std::ofstream f(path);
    if (!f) return false;

    f << "texture=" << g_TextureBuffer << "\n";
    f << "rotateCube=" << (g_RotateCube ? 1 : 0) << "\n";
    f << "cameraFov=" << cameraFov << "\n";

    f << "environmentIntensity=" << g_EnvironmentIntensity << "\n";
    f << "lightIntensity=" << g_LightIntensity << "\n";
    f << "lightColor=" << g_LightColor[0] << " " << g_LightColor[1] << " " << g_LightColor[2] << "\n";
    f << "lightDirection=" << g_LightDirection[0] << " " << g_LightDirection[1] << " " << g_LightDirection[2] << "\n";

    f << "pointEnabled=" << (scenePointLight.enabled ? 1 : 0) << "\n";
    f << "pointColor=" << scenePointLight.color.x << " " << scenePointLight.color.y << " " << scenePointLight.color.z << "\n";
    f << "pointIntensity=" << scenePointLight.intensity << "\n";
    f << "pointRadius=" << scenePointLight.radius << "\n";
    f << "pointPosition=" << scenePointLight.position.x << " " << scenePointLight.position.y << " " << scenePointLight.position.z << "\n";
    return true;
}

inline bool LoadGameSettings(const char* path = GameSettingsPath())
{
    std::ifstream f(path);
    if (!f) return false;   // no file: keep the default values

    std::string line;
    while (std::getline(f, line))
    {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;

        std::string key = line.substr(0, eq);
        std::istringstream v(line.substr(eq + 1));

        if (key == "texture")
        {
            std::string s = line.substr(eq + 1);
            std::strncpy(g_TextureBuffer, s.c_str(), sizeof(g_TextureBuffer) - 1);
            g_TextureBuffer[sizeof(g_TextureBuffer) - 1] = '\0';
        }
        else if (key == "rotateCube")           { int i = 0; v >> i; g_RotateCube = (i != 0); }
        else if (key == "cameraFov")            { v >> cameraFov; }
        else if (key == "environmentIntensity") { v >> g_EnvironmentIntensity; }
        else if (key == "lightIntensity")       { v >> g_LightIntensity; }
        else if (key == "lightColor")           { v >> g_LightColor[0] >> g_LightColor[1] >> g_LightColor[2]; }
        else if (key == "lightDirection")       { v >> g_LightDirection[0] >> g_LightDirection[1] >> g_LightDirection[2]; }
        else if (key == "pointEnabled")         { int i = 0; v >> i; scenePointLight.enabled = (i != 0); }
        else if (key == "pointColor")           { v >> scenePointLight.color.x >> scenePointLight.color.y >> scenePointLight.color.z; }
        else if (key == "pointIntensity")       { v >> scenePointLight.intensity; }
        else if (key == "pointRadius")          { v >> scenePointLight.radius; }
        else if (key == "pointPosition")        { v >> scenePointLight.position.x >> scenePointLight.position.y >> scenePointLight.position.z; }
    }
    return true;
}
