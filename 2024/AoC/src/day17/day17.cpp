#include "day17.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"
#include "helper/function.hpp"

using namespace nightruby::aoc::day17;

void nightruby::aoc::runday17() {
    std::cout << "Day 17\n";

    const auto state = readInput<State>("inputs/day17.txt", State(), convertLine);

    auto computer = new Computer(state.A, state.B, state.C);

    const std::vector<int> out = computer->RunProgram(state.program);
    std::string outStr;
    for (int i = 0; i < out.size()-1; ++i) {
        outStr += std::to_string(out[i]) + ",";
    }
    outStr += std::to_string(out[out.size()-1]);
    
    std::cout << "Challenge 1: " << outStr;

    std::cout << "\n";
    
    std::cout << "Challenge 2: " << findLowestAForCopy(state.program); //266932601404433

    std::cout << "\n\n";
}
