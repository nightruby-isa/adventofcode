#include "day04.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"
#include "helper/function.hpp"
#include "helper/vector.hpp"

using namespace nightruby::aoc::day04;

void nightruby::aoc::runday04() {
    std::cout << "Day 04\n";

    const auto state = readInput<State>("inputs/day04.txt", State(), convertLine);
    
    std::vector<std::vector<int32_t>> allowedDirections{
        {-1,-1},
        {-1, 0},
        {-1, 1},
        { 0,-1},
        { 0, 1},
        { 1,-1},
        { 1, 0},
        { 1, 1}
        };

    const auto starts = searchCharacter(state.chars, 'X');
    const auto matchMap = map<std::vector<int32_t>, std::vector<bool>>(starts, [&allowedDirections, &state](std::vector<int32_t> start) {
        return map<std::vector<int32_t>, bool>(allowedDirections, [start, &state](std::vector<int32_t> dir) {
            return matchesWord(start, "XMAS", dir, state.chars);
        }); 
    });
    
    std::cout << "Challenge 1: " << sum(flatten(matchMap));

    std::cout << "\n";
    
    std::cout << "Challenge 2: ";

    std::cout << "\n\n";
}
