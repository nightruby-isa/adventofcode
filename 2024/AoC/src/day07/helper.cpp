#include "helper.hpp"

#include <iostream>
#include <set>

#include "helper/string.hpp"

nightruby::aoc::day07::State nightruby::aoc::day07::convertLine(const std::string& line, const State& state) {
    std::vector calibrations(state.calibrations);

    std::vector calibration = splitVector(line, ":? ");

    calibrations.insert(calibrations.end(), calibration);
    
    return {
        .calibrations = calibrations
    };
}

int64_t nightruby::aoc::day07::add(const int64_t& a, const int64_t& b) {
    return a + b;
}
int64_t nightruby::aoc::day07::mul(const int64_t& a, const int64_t& b) {
    return a * b;
}
int64_t nightruby::aoc::day07::concat(const int64_t& a, const int64_t& b) {
    return std::stoll(std::to_string(a) + std::to_string(b));
}

int64_t nightruby::aoc::day07::checkCalibration(
    const std::vector<int64_t>& calibration,
    const std::vector<std::function<int64_t(const int64_t&, const int64_t&)>>& operators) {
    int64_t desiredResult = calibration[0];

    std::set<int64_t> tempResults;
    tempResults.insert(calibration[1]);
    std::set<int64_t> nextResults;
    
    for (int calIdx = 2; calIdx < calibration.size(); ++calIdx) {
        for (auto tempResult : tempResults) {
            for (const auto& _operator : operators) {
                int64_t newResult = _operator(tempResult, calibration[calIdx]);

                if (newResult <= desiredResult) {
                    nextResults.insert(newResult);
                }
            }
        }

        tempResults = nextResults;
        nextResults = std::set<int64_t>();
    }

    return tempResults.contains(desiredResult) ? desiredResult : 0;
}
