#pragma once

#include <set>
#include <string>
#include <unordered_map>
#include <vector>

namespace nightruby::aoc::day12 {
    struct State {
        std::vector<std::vector<char>> map;
    };

    State convertLine(const std::string& line, const State& state);

    struct Region {
        char plant;
        std::set<std::vector<int32_t>> plots;
    };
    
    std::vector<Region> getRegions(const std::vector<std::vector<char>>& map);

    int32_t calculateRegionPrice(const Region& region);

    int32_t calculateRegionPriceBulk(const Region& region);

    int32_t calculateSummedPrice(const std::vector<Region>& regions);

    int32_t calculateSummedPriceBulk(const std::vector<Region>& regions);
}
