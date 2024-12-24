#include "day24.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"

using namespace nightruby::aoc::day24;

void nightruby::aoc::runday24() {
    std::cout << "Day 24\n";

    const auto state = readInput<State>("inputs/day24.txt", State(), convertLine);

    auto gates = createGateStructure(state.plans);
    
    std::cout << "Challenge 1: " << getCombinedGateOutput(gates);

    std::cout << "\n";
    
    std::cout << "Challenge 2: ";

    std::cout << "\n\n";
}
