#include "day20.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"
#include "helper/function.hpp"

using namespace nightruby::aoc::day20;

void nightruby::aoc::runday20() {
    std::cout << "Day 20\n";

    const auto state = readInput<State>("inputs/day20.txt", State(), convertLine);

    std::cout << "Challenge 1: " << calculateNumberOfCheatsSavingAtLeastX(state.wallMap, state.startPoint, state.endPoint, 100, cheatsUpTo2() );

    std::cout << "\n";
    
    std::cout << "Challenge 2: " << calculateNumberOfCheatsSavingAtLeastX(state.wallMap, state.startPoint, state.endPoint, 100, cheatsUpTo20() );

    std::cout << "\n\n";
}
