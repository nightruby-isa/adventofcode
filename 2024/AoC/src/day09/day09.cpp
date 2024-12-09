#include "day09.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"
#include "helper/function.hpp"

using namespace nightruby::aoc::day09;

void nightruby::aoc::runday09() {
    std::cout << "Day 09\n";

    const auto state = readInput<State>("inputs/day09.txt", State(), convertLine);
    
    std::cout << "Challenge 1: " << calcChecksum(cleanupFreeSpace(state.diskMap));

    std::cout << "\n";
    
    std::cout << "Challenge 2: " << calcChecksum(basicDefrag(state.diskMap));

    std::cout << "\n\n";
}
