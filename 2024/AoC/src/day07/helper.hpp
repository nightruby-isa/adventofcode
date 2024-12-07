#pragma once

#include <functional>
#include <set>
#include <string>
#include <vector>

namespace nightruby::aoc::day07 {
    struct State {
        std::vector<std::vector<std::string>> calibrations;
    };

    State convertLine(const std::string& line, const State& state);

    int64_t add(const int64_t& a, const int64_t& b);
    int64_t mul(const int64_t& a, const int64_t& b);
    int64_t concat(const int64_t& a, const int64_t& b);
    
    int64_t checkCalibration(
        const std::vector<int64_t>& calibration,
        const std::vector<std::function<int64_t(const int64_t&, const int64_t&)>>& operators);
}
