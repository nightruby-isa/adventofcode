#pragma once
#include <list>
#include <string>
#include <unordered_map>

namespace nightruby::aoc::day01 {
    struct State {
        std::list<int32_t> listA;
        std::list<int32_t> listB;
    };

    State convertLine(const std::string& line, const State& state);
    
    std::list<int32_t> sortList(const std::list<int32_t>& list);
    
    std::unordered_map<int32_t, int32_t> countOccurrences(const std::list<int32_t>& list);

    std::list<int32_t> calcDifferences(const std::list<int32_t>& listA, const std::list<int32_t>& listB);

    std::list<int32_t> calcSimilarity(const std::list<int32_t>& list, const std::unordered_map<int32_t, int32_t>& occurrencesByValue);

    int32_t sumList(const std::list<int32_t>& list);
}
