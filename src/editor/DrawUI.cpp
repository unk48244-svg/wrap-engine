#include "render/modelsSystem.h"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "TextEditor.h"
#include "lightning/pnt_light.h"
#include "GameBuild.h"
#include "GameSettings.h"

extern float cameraFov;

char g_TextureBuffer[256] = "snow";
bool g_RotateCube = false;

// НАСТРОЙКИ МОДЕЛИ
char g_ModelPathBuffer[256] = "assets/models/";
char g_ModelNameBuffer[256] = "model.obj";
char g_ModelTextureBuffer[256] = "brick";
glm::vec3 g_ModelPosition = glm::vec3(0.0f, 0.0f, 4.0f);
float g_ModelScale = 1.0f;
Mesh g_CustomModel;
bool g_ShowCustomModel = false;

TextEditor g_ScriptEditor;

// LIGHT SETTINGS
float g_EnvironmentIntensity = 0.08f;
float g_LightIntensity = 0.35f;

float g_LightColor[3] = {
    1.0f, 0.95f, 0.85f
};

float g_LightDirection[3] = {
    -0.5f, -1.0f, -0.3f
};

void InitTextEditor()
{
    TextEditor::LanguageDefinition language =
        TextEditor::LanguageDefinition::CPlusPlus();

    g_ScriptEditor.SetLanguageDefinition(language);

    g_ScriptEditor.SetText(
        "// JavaScript Example\n"
        "\n"
        "let rotation = 0;\n"
        "let speed = 2.0;\n"
        "\n"
        "function Start() {\n"
        "    console.log(\"Engine started!\");\n"
        "}\n"
        "\n"
        "function Update(deltaTime) {\n"
        "    rotation += speed * deltaTime;\n"
        "\n"
        "    if (rotation >= 360) {\n"
        "        rotation = 0;\n"
        "    }\n"
        "}\n"
        "\n"
        "Start();\n"
    );
}

void InitUserInterface(GLFWwindow* window)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    (void)io;

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    InitTextEditor();
}

void Start()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    // SETTINGS WINDOW
    ImGui::Begin("Settings");

    ImGui::Text("Texture Manager");

    ImGui::InputText(
        "texture",
        g_TextureBuffer,
        sizeof(g_TextureBuffer)
    );

    ImGui::Checkbox("Rotate Cube", &g_RotateCube);

    ImGui::Separator();

    // MODEL LOADER
    ImGui::Text("Model Loader (.obj)");

    ImGui::InputText(
        "Folder Path",
        g_ModelPathBuffer,
        sizeof(g_ModelPathBuffer)
    );

    ImGui::InputText(
        "File Name",
        g_ModelNameBuffer,
        sizeof(g_ModelNameBuffer)
    );

    ImGui::InputText(
        "Model Texture",
        g_ModelTextureBuffer,
        sizeof(g_ModelTextureBuffer)
    );

    ImGui::DragFloat3(
        "Model Position",
        glm::value_ptr(g_ModelPosition),
        0.1f
    );

    ImGui::DragFloat(
        "Model Scale",
        &g_ModelScale,
        0.05f,
        0.01f,
        100.0f
    );

    if (ImGui::Button("Load & Render Model"))
    {
        std::string fullPath = std::string(g_ModelPathBuffer);
        if (!fullPath.empty() && fullPath.back() != '/' && fullPath.back() != '\\')
        {
            fullPath += "/";
        }
        fullPath += std::string(g_ModelNameBuffer);

        if (g_CustomModel.VAO != 0) {
            glDeleteVertexArrays(1, &g_CustomModel.VAO);
            glDeleteBuffers(1, &g_CustomModel.VBO);
            g_CustomModel.VAO = 0;
            g_CustomModel.VBO = 0;
        }

        g_CustomModel = loadModel(fullPath);

        if (g_CustomModel.vertexCount > 0) {
            g_ShowCustomModel = true;
        }
    }

    ImGui::SameLine();
    ImGui::Checkbox("Show Model", &g_ShowCustomModel);

    if (g_CustomModel.vertexCount > 0) {
        ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "Loaded vertices: %d", g_CustomModel.vertexCount);
    }
    if (!g_CustomModel.err.empty()) {
        ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "Error: %s", g_CustomModel.err.c_str());
    }
    if (!g_CustomModel.warn.empty()) {
        ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1.0f), "Warn: %s", g_CustomModel.warn.c_str());
    }

    ImGui::Separator();

    // CAMERA SETTINGS
    ImGui::Text("Camera Settings");

    ImGui::SliderFloat(
        "Field of View",
        &cameraFov,
        30.0f,
        150.0f,
        "%.0f deg"
    );

    ImGui::Separator();

    // LIGHT SETTINGS
    ImGui::Text("Lighting Settings");

    ImGui::SliderFloat(
        "Environment Light",
        &g_EnvironmentIntensity,
        0.0f,
        0.5f
    );

    ImGui::Separator();

    // DIRECTIONAL LIGHT
    ImGui::Text("Directional Light");

    ImGui::ColorEdit3(
        "Directional Color",
        g_LightColor
    );

    ImGui::SliderFloat(
        "Directional Intensity",
        &g_LightIntensity,
        0.0f,
        5.0f
    );

    ImGui::SliderFloat3(
        "Light Direction",
        g_LightDirection,
        -1.0f,
        1.0f
    );

    ImGui::Separator();

    // POINT LIGHT
    ImGui::Text("Point Light");

    ImGui::Checkbox(
        "Enable Point Light",
        &scenePointLight.enabled
    );

    ImGui::ColorEdit3(
        "Point Color",
        glm::value_ptr(scenePointLight.color)
    );

    ImGui::SliderFloat(
        "Point Intensity",
        &scenePointLight.intensity,
        0.0f,
        5.0f
    );

    ImGui::SliderFloat(
        "Point Radius",
        &scenePointLight.radius,
        0.1f,
        30.0f
    );

    ImGui::SliderFloat3(
        "Point Position",
        glm::value_ptr(scenePointLight.position),
        -20.0f,
        20.0f
    );

    ImGui::Separator();

    // BUILD
    ImGui::Text("Build");

    BuildState buildState = g_buildState.load();

    if (buildState == BuildState::Building)
        ImGui::BeginDisabled();

    if (ImGui::Button("Build Game"))
    {
        SaveGameSettings();
        startGameBuild();
    }

    if (buildState == BuildState::Building)
        ImGui::EndDisabled();

    ImGui::SameLine();

    switch (buildState)
    {
        case BuildState::Building:
            ImGui::TextUnformatted("Building...");
            break;
        case BuildState::Done:
            ImGui::TextUnformatted("Done: build/game/Game.exe");
            break;
        case BuildState::Failed:
            ImGui::TextUnformatted("Failed. See build/game/build_log.txt");
            break;
        default:
            break;
    }

    ImGui::Separator();

    if (ImGui::Button("Reset Lighting"))
    {
        g_EnvironmentIntensity = 0.08f;

        g_LightColor[0] = 1.0f;
        g_LightColor[1] = 0.95f;
        g_LightColor[2] = 0.85f;

        scenePointLight.position = glm::vec3(0.0f, 3.0f, 0.0f);
        scenePointLight.color = glm::vec3(1.0f, 0.95f, 0.85f);
        scenePointLight.intensity = 1.0f;
        scenePointLight.radius = 10.0f;
        scenePointLight.enabled = true;
    }

    ImGui::End();

    // SCRIPT EDITOR WINDOW
    ImGui::Begin("Script Editor");

    ImGui::SetWindowFontScale(1.0f);

    g_ScriptEditor.Render(
        "Code Editor",
        ImVec2(-1.0f, -1.0f)
    );

    ImGui::SetWindowFontScale(1.0f);

    ImGui::End();

    // RENDER
    ImGui::Render();

    ImGui_ImplOpenGL3_RenderDrawData(
        ImGui::GetDrawData()
    );
}

void ShutdownUserInterface()
{
    SaveGameSettings();

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}