#pragma once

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
