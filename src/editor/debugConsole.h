#pragma once

#include <functional>
#include <map>
#include <string>
#include <vector>

struct Console {
    using Args = std::vector<std::string>;  // args[0] - имя команды

    bool open = false;
    std::vector<std::string> lines;
    std::map<std::string, std::function<void(Console&, const Args&)>> commands;
    char input[256] = "";
    bool focus = false, scroll = false;

    Console();
    void Log(const char* fmt, ...);
    void Execute(const std::string& line);
    void Draw();
};