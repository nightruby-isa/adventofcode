#include "day14.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"
#include "helper/function.hpp"

using namespace nightruby::aoc::day14;

void nightruby::aoc::runday14() {
    std::cout << "Day 14\n";

    const auto state = readInput<State>("inputs/day14.txt", State(), convertLine);
    // const auto size = Vector(11, 7);
    const auto size = Vector(101, 103);
    
    std::cout << "Challenge 1: " << calcSafetyFactor(simulateRobots(state.robots, size, 100), size);

    std::cout << "\n";
    
    std::cout << "Challenge 2: " << "\n";
    simulateAndPrintSteps(state.robots, size, 4000, 10000);

    std::cout << "\n\n";
}
