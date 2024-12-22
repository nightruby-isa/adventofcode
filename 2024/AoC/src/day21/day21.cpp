#include "day21.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"
#include "helper/function.hpp"

using namespace nightruby::aoc::day21;

void nightruby::aoc::runday21() {
    std::cout << "Day 21\n";

    const auto state = readInput<State>("inputs/day21.txt", State(), convertLine);
    
    std::cout << "Challenge 1: " << calcTotalComplexities(state.doorCodes, 2);

    std::cout << "\n";
    
    std::cout << "Challenge 2: " << calcTotalComplexities(state.doorCodes, 25);

    std::cout << "\n\n";
}
