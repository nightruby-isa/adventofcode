#include "helper.hpp"

#include "helper/string.hpp"

nightruby::aoc::day03::State nightruby::aoc::day03::convertLine(const std::string& line, const State& state) {
    auto muls(state.muls);

    auto m = matches(line, "mul\\([0-9]+,[0-9]+\\)");
    
    muls.insert(muls.end(), m.begin(), m.end());
    
    return {
        .muls = muls
    };
}

int32_t nightruby::aoc::day03::evaluateMul(std::string s) {
    const auto values = matchGroups(s, "mul\\(([0-9]+),([0-9]+)\\)");
    return std::stoi(values[0]) * std::stoi(values[1]);
}
