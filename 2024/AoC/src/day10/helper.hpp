#pragma once

#include <string>
#include <vector>

namespace nightruby::aoc::day10 {
    struct State {
        std::vector<std::vector<int32_t>> topographicalMap;
    };

    State convertLine(const std::string& line, const State& state);

    std::vector<std::vector<int32_t>> scoreTrails(std::vector<std::vector<int32_t>> topographicalMap);

    std::vector<std::vector<int32_t>> rateTrails(std::vector<std::vector<int32_t>> topographicalMap);
}
