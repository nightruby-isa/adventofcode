#include "helper.hpp"

#include "helper/map.hpp"
#include "helper/string.hpp"


nightruby::aoc::day01::State nightruby::aoc::day01::convertLine(const std::string& line, const State& state) {
    auto parts = splitList(line, "\\s+");

    auto a(state.listA);
    auto b(state.listB);
    
    a.push_back(std::stoi(parts.front()));
    b.push_back(std::stoi(parts.back()));
    
    return {
        .listA = a,
        .listB = b
    };
}

std::list<int32_t> nightruby::aoc::day01::sortList(const std::list<int32_t>& list) {
    auto newList(list);
    newList.sort();
    return newList;
}

std::unordered_map<int32_t, int32_t> nightruby::aoc::day01::countOccurrences(const std::list<int32_t>& list) {
    std::unordered_map<int32_t, int32_t> map;

    for (auto value : list) {
        map.insert_or_assign(value, findOr(map, value, 0) + 1);
    }
    
    return map;
}

std::list<int32_t> nightruby::aoc::day01::calcDifferences(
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

std::list<int32_t> nightruby::aoc::day01::calcSimilarity(
    const std::list<int32_t>& list,
    const std::unordered_map<int32_t, int32_t>& occurrencesByValue) {
    std::list<int32_t> differences;

    for (auto value : list) {
        differences.push_back(value * findOr(occurrencesByValue, value, 0));
    }

    return differences;
}

int32_t nightruby::aoc::day01::sumList(const std::list<int32_t>& list) {
    auto sum = 0;

    for (const auto value : list) {
        sum += value;
    }

    return sum;
}
