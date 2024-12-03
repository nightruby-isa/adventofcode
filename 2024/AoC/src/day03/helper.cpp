#include "helper.hpp"

#include "helper/string.hpp"

nightruby::aoc::day03::State nightruby::aoc::day03::convertLine(const std::string& line, const State& state) {
    auto muls(state.muls);

    auto m = getMatches(line, "mul\\([0-9]+,[0-9]+\\)|do\\(\\)|don't\\(\\)");
    
    muls.insert(muls.end(), m.begin(), m.end());
    
    return {
        .muls = muls
    };
}

int32_t nightruby::aoc::day03::evaluateMul(std::string s) {
    const auto values = getMatchedGroups(s, "mul\\(([0-9]+),([0-9]+)\\)");
    if (values.empty()) {
        return 0;
    }
    return std::stoi(values[0]) * std::stoi(values[1]);
}

std::vector<std::string> nightruby::aoc::day03::purge(std::vector<std::string> instructions) {
    std::vector<std::string> ins;
    bool isActive = true;
    
    for (auto instruction : instructions) {
        if (isActive) {
            if (matches(instruction, "don't\\(\\)")) {
                isActive = false;
            }
            
            ins.insert(ins.end(), instruction);
        } else {
            if (matches(instruction, "do\\(\\)")) {
                isActive = true;
            }
        }
    }

    return ins;
}
