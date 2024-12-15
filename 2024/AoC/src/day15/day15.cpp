#include "day15.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"
#include "helper/function.hpp"

using namespace nightruby::aoc::day15;

void nightruby::aoc::runday15() {
    std::cout << "Day 15\n";

    const auto state = readInput<State>("inputs/day15.txt", State(), convertLine);

    const auto simStateC1 = simulateMovement(state.map, state.robotPosition, state.movements);
    std::cout << "Challenge 1: " << calcWarehouseGPS(simStateC1.first);

    std::cout << "\n";

    const auto dataC2 = inflateWarehouse(state.map, state.robotPosition);
    const auto simStateC2 = simulateWideWarehouse(dataC2.first, dataC2.second, state.movements);
    std::cout << "Challenge 2: " << calcWarehouseGPS(simStateC2.first);

    std::cout << "\n\n";
}
