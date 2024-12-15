#pragma once

#include <string>
#include <vector>

namespace nightruby::aoc::day13 {
    struct Vector {
        int64_t x;
        int64_t y;

        Vector invert();
        
        Vector operator+(Vector v);
    };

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
