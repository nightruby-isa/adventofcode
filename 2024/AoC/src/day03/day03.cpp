#include "day03.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"
#include "helper/function.hpp"
#include "helper/vector.hpp"

using namespace nightruby::aoc::day03;

void nightruby::aoc::runday03() {
    std::cout << "Day 03\n";

    const auto state = readInput<State>("inputs/day03.txt", State(), convertLine);
    
    std::cout << "Challenge 1: Sum of multiplication is " << sum(map<std::string, int32_t>(state.muls, evaluateMul));

    std::cout << "\n";
    
    std::cout << "Challenge 2: Sum of multiplication is " << sum(map<std::string, int32_t>(purge(state.muls), evaluateMul));

    std::cout << "\n\n";
}
