#pragma once

#include <string>
#include <vector>

namespace nightruby::aoc::day09 {
    struct State {
        std::vector<int32_t> diskMap;
    };

    State convertLine(const std::string& line, const State& state);

    std::vector<std::vector<int32_t>> cleanupFreeSpace(std::vector<int32_t> diskMap);
    std::vector<std::vector<int32_t>> basicDefrag(std::vector<int32_t> diskMap);

    int64_t calcChecksum(std::vector<std::vector<int32_t>> blockMap);
}
