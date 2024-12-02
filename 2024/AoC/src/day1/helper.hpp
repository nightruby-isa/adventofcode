#pragma once
#include <list>
#include <string>

namespace nightruby::aoc::day1 {
    struct State {
        std::list<int32_t> listA;
        std::list<int32_t> listB;
    };

    State convertLine(const std::string& line, const State& state);
    
    std::list<int32_t> sortList(const std::list<int32_t>& list);

    std::list<int32_t> calcDifferences(const std::list<int32_t>& listA, const std::list<int32_t>& listB);

    int32_t sumList(const std::list<int32_t>& list);
}
