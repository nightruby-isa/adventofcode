#include "day12.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"
#include "helper/function.hpp"

using namespace nightruby::aoc::day12;

void nightruby::aoc::runday12() {
    std::cout << "Day 12\n";

    const auto state = readInput<State>("inputs/day12.txt", State(), convertLine);
    const auto regions = getRegions(state.map);
    
    std::cout << "Challenge 1: " << calculateSummedPrice(regions);

    std::cout << "\n";
    
    std::cout << "Challenge 2: " << calculateSummedPriceBulk(regions);

    std::cout << "\n\n";
}
