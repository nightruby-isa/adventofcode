#include "day13.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"
#include "helper/function.hpp"

using namespace nightruby::aoc::day13;

void nightruby::aoc::runday13() {
    std::cout << "Day 13\n";

    const auto state = readInput<State>("inputs/day13.txt", State(), convertLine);
    if (!state.tempLines.empty()) {
        throw std::exception("malformed input");
    }
    
    std::cout << "Challenge 1: " << calcOptimizedTokenPrice(state.machines);

    std::cout << "\n";
    
    std::cout << "Challenge 2: " << calcOptimizedTokenPrice(state.machines, Vector(10000000000000, 10000000000000));

    std::cout << "\n\n";
}
