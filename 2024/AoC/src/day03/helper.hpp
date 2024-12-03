#pragma once

#include <string>
#include <vector>

namespace nightruby::aoc::day03 {
    struct State {
        std::vector<std::string> muls;
    };

    State convertLine(const std::string& line, const State& state);

    int32_t evaluateMul(std::string s);

    std::vector<std::string> purge(std::vector<std::string> instructions);
}
