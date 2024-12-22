#include "day22.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"
#include "helper/function.hpp"
#include "helper/vector.hpp"

using namespace nightruby::aoc::day22;

void nightruby::aoc::runday22() {
    std::cout << "Day 22\n";

    const auto state = readInput<State>("inputs/day22.txt", State(), convertLine);
    
    std::cout << "Challenge 1: " << sum(map<int64_t, int64_t>(state.initialValues, partial<int64_t, int64_t, int64_t>(getRand, 2000)));

    std::cout << "\n";
    
    std::cout << "Challenge 2: " << getMaxPrice(state.initialValues, 2000);

    std::cout << "\n\n";
}
