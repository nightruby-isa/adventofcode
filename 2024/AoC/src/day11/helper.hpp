#pragma once

#include <functional>
#include <string>
#include <vector>

namespace nightruby::aoc::day11 {
    struct State {
        std::vector<int64_t> stones;
    };

    State convertLine(const std::string& line, const State& state);

    std::pair<bool, std::vector<int64_t>> tryZeroToOne(const int64_t& in);
    std::pair<bool, std::vector<int64_t>> trySplit(const int64_t& in);
    std::pair<bool, std::vector<int64_t>> doMultiplication(const int64_t& in);
    
    std::vector<int64_t> modifyStones(const std::vector<int64_t>& stones, const std::vector<std::function<std::pair<bool, std::vector<int64_t>>(const int64_t&)>>& modificationRules);

    std::vector<int64_t> applyModificationXTimes(const std::vector<int64_t>& stones, const std::vector<std::function<std::pair<bool, std::vector<int64_t>>(const int64_t&)>>& modificationRules, const int32_t& amount);

    int64_t applyModificationXTimesThreaded(const std::vector<int64_t>& stones, const std::vector<std::function<std::pair<bool, std::vector<int64_t>>(const int64_t&)>>& modificationRules, const int32_t& amount);

    int64_t applyModificationsMapped(const std::vector<int64_t>& stones, const int32_t& amount);
}
