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

    std::vector<std::vector<std::vector<char>>> patterns{
            {
                {'M', 0 ,'M'},
                { 0 ,'A', 0},
                {'S', 0 ,'S'}
            },{
                {'S', 0 ,'M'},
                { 0 ,'A', 0},
                {'S', 0 ,'M'}
            },{
                {'M', 0 ,'S'},
                { 0 ,'A', 0},
                {'M', 0 ,'S'}
            },{
                {'S', 0 ,'S'},
                { 0 ,'A', 0},
                {'M', 0 ,'M'}
            },
    };
    
    const auto starts2 = searchCharacter(state.chars, 'A');
    const auto matchMap2 = map<std::vector<int32_t>, std::vector<bool>>(starts2, [&patterns, &state](std::vector<int32_t> start) {
        return map<std::vector<std::vector<char>>, bool>(patterns, [start, &state](std::vector<std::vector<char>> pattern) {
            return matchesPattern(start, pattern, {-1,-1}, state.chars);
        }); 
    });
    
    std::cout << "Challenge 2: " << sum(flatten(matchMap2));

    std::cout << "\n\n";
}
