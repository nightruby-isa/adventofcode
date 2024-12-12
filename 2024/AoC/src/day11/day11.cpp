#include "day11.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"
#include "helper/function.hpp"

using namespace nightruby::aoc::day11;

void nightruby::aoc::runday11() {
    std::cout << "Day 11\n";

    const auto state = readInput<State>("inputs/day11.txt", State(), convertLine);
    
    // std::cout << "Challenge 1: " << applyModificationXTimes(state.stones, {tryZeroToOne, trySplit, doMultiplication}, 25).size();
    // std::cout << "Challenge 1: " << applyModificationXTimesThreaded(state.stones, {tryZeroToOne, trySplit, doMultiplication}, 25);
    std::cout << "Challenge 1: " << applyModificationsMapped(state.stones, 25);

    std::cout << "\n";
    
    // std::cout << "Challenge 2: " << applyModificationXTimesThreaded(state.stones, {tryZeroToOne, trySplit, doMultiplication}, 75);
    std::cout << "Challenge 2: " << applyModificationsMapped(state.stones, 75);

    std::cout << "\n\n";
}