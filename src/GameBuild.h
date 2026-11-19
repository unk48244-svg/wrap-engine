#pragma once
// Starts build_game.bat in a separate thread, so the editor does not freeze.
// Run the editor from the project root (the folder where build_game.bat is).
#include <atomic>
#include <cstdlib>
#include <thread>

enum class BuildState { Idle, Building, Done, Failed };

inline std::atomic<BuildState> g_buildState{BuildState::Idle};

inline void startGameBuild() {
    if (g_buildState == BuildState::Building) return;   // already running
    g_buildState = BuildState::Building;
    std::thread([] {
        int code = std::system("build_game.bat");
        g_buildState = (code == 0) ? BuildState::Done : BuildState::Failed;
    }).detach();
}

// Example for your ImGui window:
//
//   #include "GameBuild.h"
//
//   if (ImGui::Button("Build Game")) startGameBuild();
//   switch (g_buildState.load()) {
//       case BuildState::Building: ImGui::Text("Building..."); break;
//       case BuildState::Done:     ImGui::Text("Done: build/game/Game.exe"); break;
//       case BuildState::Failed:   ImGui::Text("Failed. See build/game/build_log.txt"); break;
//       default: break;
//   }
