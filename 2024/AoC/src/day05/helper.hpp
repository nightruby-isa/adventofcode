#pragma once

#include <string>
#include <unordered_map>

namespace nightruby::aoc::day05 {
    struct State {
        std::unordered_map<std::string, std::string> printRules;
        std::vector<std::vector<std::string>> printJobs;
    };

    State convertLine(const std::string& line, const State& state);
}
