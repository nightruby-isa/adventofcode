#include "day06.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"
#include "helper/function.hpp"
#include "helper/vector.hpp"

using namespace nightruby::aoc::day06;

void nightruby::aoc::runday06() {
    std::cout << "Day 06\n";

    const auto state = readInput<State>("inputs/day06.txt", State(), convertLine);
    
    std::cout << "Challenge 1: " << sum(flatten(paintWalkPath(state.map, state.startPosition, DirUp, turnRight)));

    std::cout << "\n";
    
    std::cout << "Challenge 2: " << sum(flatten(paintNewObstaclePointsForLoop(state.map, state.startPosition, DirUp, turnRight)));

    std::cout << "\n\n";
}
