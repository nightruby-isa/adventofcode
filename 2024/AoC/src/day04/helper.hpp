#pragma once

#include <string>
#include <vector>

namespace nightruby::aoc::day04 {
    struct State {
        std::vector<std::vector<char>> chars;
    };

    State convertLine(const std::string& line, const State& state);

    std::vector<std::vector<int32_t>> searchCharacter(const std::vector<std::vector<char>>& chars, const char& charToSearch);

    bool matchesWord(const std::vector<int32_t>& startPoint, const std::string& word, const std::vector<int32_t>& direction, const std::vector<std::vector<char>>& chars);

    bool matchesPattern(const std::vector<int32_t>& startPoint, const std::vector<std::vector<char>>& pattern, const std::vector<int32_t>& offset, const std::vector<std::vector<char>>& chars);
}
