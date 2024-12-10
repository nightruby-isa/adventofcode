#include "day10.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"
#include "helper/function.hpp"
#include "helper/vector.hpp"

using namespace nightruby::aoc::day10;

void nightruby::aoc::runday10() {
    std::cout << "Day 10\n";

    const auto state = readInput<State>("inputs/day10.txt", State(), convertLine);
    
    std::cout << "Challenge 1: " << sum(flatten(scoreTrails(state.topographicalMap)));

    std::cout << "\n";
    
    std::cout << "Challenge 2: "  << sum(flatten(rateTrails(state.topographicalMap)));

    std::cout << "\n\n";
}
