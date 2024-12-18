#include "day18.hpp"

#include <iostream>
#include <unordered_set>

#include "helper.hpp"
#include "helper/file.hpp"
#include "helper/function.hpp"

using namespace nightruby::aoc::day18;

void nightruby::aoc::runday18() {
    std::cout << "Day 18\n";

    const auto state = readInput<State>("inputs/day18.txt", State(), convertLine);

    const auto fieldSize = 70;
    const auto predrop = 1024;
    
    std::unordered_set<Vector> startObstacles;
    for (int i = 0; i < predrop; ++i) {
        startObstacles.insert(state.bytePositions[i]);
    }
    
    std::cout << "Challenge 1: " << astar(startObstacles, {0,0}, {fieldSize, fieldSize}, fieldSize, fieldSize).size() - 1; // extra for start field

    std::cout << "\n";

    auto blockPosition = findFirstBlocking(state.bytePositions, {0, 0}, {fieldSize, fieldSize}, fieldSize, fieldSize);
    std::cout << "Challenge 2: " << blockPosition.x << "," << blockPosition.y;

    std::cout << "\n\n";
}
