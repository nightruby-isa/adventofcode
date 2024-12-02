#include "day01.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"

using namespace nightruby::aoc::day01;

void nightruby::aoc::runday01() {
    std::cout << "Day 01\n";

    const auto state = readInput<State>("inputs/day01.txt", State(), convertLine);

    std::cout << "Challenge 1: Difference of list is " << sumList(calcDifferences(sortList(state.listA), sortList(state.listB)));
    std::cout << "\n";
    std::cout << "Challenge 2: Similarity of list is " << sumList(calcSimilarity(state.listA, countOccurrences(state.listB)));

    std::cout << "\n\n";
}
