// Used only in the game build (Game.exe).
// The editor UI (DrawUI.cpp) does not exist there, so the functions do nothing
// (except loading the settings) and the variables that the editor normally owns
// are defined here, because update.cpp reads them.
// The default values below are used only if game_settings.txt is missing.
#include <GLFW/glfw3.h>

#include "GameSettings.h"

char g_TextureBuffer[256] = "snow";
bool g_RotateCube = false;

float g_EnvironmentIntensity = 0.08f;
float g_LightIntensity = 0.35f;

float g_LightColor[3] = {
    1.0f, 0.95f, 0.85f
};

float g_LightDirection[3] = {
    -0.5f, -1.0f, -0.3f
};

// Loads the last settings that were saved by the editor.
void InitUserInterface(GLFWwindow*)
{
    LoadGameSettings();
}

void ShutdownUserInterface() {}
void Start() {}