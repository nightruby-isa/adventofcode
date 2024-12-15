#pragma once

#include <string>
#include <vector>

#include "helper/math.hpp"

namespace nightruby::aoc::day13 {
    struct Machine {
        Vector a;
        Vector b;
        Vector prize;
    };
    
    struct State {
        std::vector<Machine> machines;
        std::vector<std::string> tempLines;
    };

    State convertLine(const std::string& line, const State& state);

    std::pair<int64_t, int64_t> findScalars(Machine machine);

    int64_t calcOptimizedTokenPrice(std::vector<Machine> machines, Vector prizeOffset = Vector(0,0));
}
