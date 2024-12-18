#include "day16.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"
#include "helper/function.hpp"

using namespace nightruby::aoc::day16;

void nightruby::aoc::runday16() {
    std::cout << "Day 16\n";

    const auto state = readInput<State>("inputs/day16.txt", State(), convertLine);

    auto [actionC1, scoreC1] = astar(state.wallMap, state.startPoint, state.endPoint, {0,1}, 1000);
    std::cout << "Challenge 1: " << scoreC1;

    std::cout << "\n";
    
    std::cout << "Challenge 2: ";

    std::cout << "\n\n";
}
