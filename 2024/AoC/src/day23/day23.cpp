#include "day23.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"
#include "helper/function.hpp"

using namespace nightruby::aoc::day23;

void nightruby::aoc::runday23() {
    std::cout << "Day 23\n";

    const auto state = readInput<State>("inputs/day23.txt", State(), convertLine);
    auto graph = createGraph(state.edges);
    
    // std::cout << "Challenge 1: " << count3NodeGraphs(graph);

    std::cout << "\n";
    
    std::cout << "Challenge 2: " << getBiggestCompleteGraph(graph).toString();

    std::cout << "\n\n";
}
