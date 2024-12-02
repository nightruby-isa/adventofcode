#include "helper.hpp"

#include "helper/string.hpp"


nightruby::aoc::day1::State nightruby::aoc::day1::convertLine(const std::string& line, const State& state) {
    auto parts = split(line, "\\s+");

    auto a(state.listA);
    auto b(state.listB);
    
    a.push_back(std::stoi(parts.front()));
    b.push_back(std::stoi(parts.back()));
    
    return {
        .listA = a,
        .listB = b
    };
}

std::list<int32_t> nightruby::aoc::day1::sortList(const std::list<int32_t>& list) {
    auto newList(list);
    newList.sort();
    return newList;
}

std::list<int32_t> nightruby::aoc::day1::calcDifferences(
    const std::list<int32_t>& listA,
    const std::list<int32_t>& listB) {
    const auto size = listA.size();
    auto itA = listA.begin();
    auto itB = listB.begin();
    
    std::list<int32_t> differences;
    
    for (unsigned int i = 0; i < size; ++i) {
        differences.push_back(abs(*itA - *itB));

        ++itA;
        ++itB;
    }

    return differences;
}

int32_t nightruby::aoc::day1::sumList(const std::list<int32_t>& list) {
    auto sum = 0;

    for (const auto value : list) {
        sum += value;
    }

    return sum;
}
