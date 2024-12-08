#include "day08.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"
#include "helper/function.hpp"
#include "helper/vector.hpp"

using namespace nightruby::aoc::day08;

void nightruby::aoc::runday08() {
    std::cout << "Day 08\n";

    const auto state = readInput<State>("inputs/day08.txt", State(), convertLine);
    
    std::cout << "Challenge 1: " << sum(flatten(calcAntiNode(state.frequencyNodeMap)));

    std::cout << "\n";
    
    std::cout << "Challenge 2: " << sum(flatten(calcAntiNodeWithResonance(state.frequencyNodeMap)));

    std::cout << "\n\n";
}
