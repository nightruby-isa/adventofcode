#include "day1.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"

using namespace nightruby::aoc::day1;

void nightruby::aoc::runDay1() {
    std::cout << "Day 01\n";

    const auto state = readInput<State>("inputs/day01.txt", State(), convertLine);

    std::cout << "Challenge 1: Difference of list is " << sumList(calcDifferences(sortList(state.listA), sortList(state.listB)));
    std::cout << "\n";
    std::cout << "Challenge 2: Similarity of list is " << sumList(calcSimilarity(state.listA, countOccurrences(state.listB)));

    std::cout << "\n";
}
