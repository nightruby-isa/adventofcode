#pragma once
#include <list>
#include <string>
#include <vector>

namespace nightruby::aoc::day02 {
    struct State {
        std::vector<std::list<uint32_t>> reports;
    };

    State convertLine(const std::string& line, const State& state);
}
