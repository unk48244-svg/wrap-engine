#include "imgui_console.h"
#include "imgui.h"
#include <cstdarg>
#include <cstdio>
#include <sstream>

Console::Console() {
    commands["help"]  = [](Console& c, const Args&) { for (auto& kv : c.commands) c.Log("  %s", kv.first.c_str()); };
    commands["clear"] = [](Console& c, const Args&) { c.lines.clear(); };
}

void Console::Log(const char* fmt, ...) {
    char buf[1024];
    va_list ap; va_start(ap, fmt); vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
    lines.push_back(buf);
    scroll = true;
}

void Console::Execute(const std::string& line) {
    Args args; std::string word;
    std::istringstream ss(line);
    while (ss >> word) args.push_back(word);
    if (args.empty()) return;

    Log("> %s", line.c_str());
    auto it = commands.find(args[0]);
    if (it != commands.end()) it->second(*this, args);
    else Log("Unknown command: %s", args[0].c_str());
}

void Console::Draw() {
    if (ImGui::IsKeyPressed(ImGuiKey_Apostrophe, false)) {
        open = !open;
        focus = true;
        ImGui::GetIO().InputQueueCharacters.clear();  // чтобы ' не попал в поле ввода
    }
    if (!open) return;

    ImGui::SetNextWindowSize(ImVec2(560, 400), ImGuiCond_FirstUseEver);
    if (ImGui::Begin("Console", &open)) {
        ImGui::BeginChild("log", ImVec2(0, -ImGui::GetFrameHeightWithSpacing()));
        for (auto& l : lines) {
            ImGui::PushTextWrapPos(0);
            ImGui::TextUnformatted(l.c_str());
            ImGui::PopTextWrapPos();
        }
        if (scroll) ImGui::SetScrollHereY(1.0f);
        scroll = false;
        ImGui::EndChild();

        if (focus) { ImGui::SetKeyboardFocusHere(); focus = false; }
        ImGui::SetNextItemWidth(-70);
        bool enter = ImGui::InputText("##in", input, sizeof input, ImGuiInputTextFlags_EnterReturnsTrue);
        ImGui::SameLine();
        bool click = ImGui::Button("Submit");

        if (enter || click) {
            Execute(input);
            input[0] = '\0';
            focus = true;
        }
    }
    ImGui::End();
}