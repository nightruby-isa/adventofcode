#pragma once

#include <string>
#include <vector>

namespace nightruby::aoc::day08 {
    struct State {
        std::vector<std::vector<char>> frequencyNodeMap;
    };

    State convertLine(const std::string& line, const State& state);
    
    std::vector<std::vector<bool>> calcAntiNode(const std::vector<std::vector<char>>& frequencyNodeMap);
    
    std::vector<std::vector<bool>> calcAntiNodeWithResonance(const std::vector<std::vector<char>>& frequencyNodeMap);
}
