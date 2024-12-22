#pragma once

#include <string>
#include <unordered_map>
#include <unordered_set>

#include "helper/math.hpp"

namespace nightruby::aoc::day20 {
    struct State {
        std::vector<std::vector<bool>> wallMap;
        Vector startPoint;
        Vector endPoint;
    };

    State convertLine(const std::string& line, const State& state);

    struct Cheat {
        Vector move;
        int64_t time;

        bool operator==(const Cheat&) const;
    };
    
    std::unordered_map<int64_t, int64_t> calculateNumberOfCheatsByTimeSaved(
        const std::vector<std::vector<bool>>& wallMap,
        const Vector& start,
        const Vector& end,
        const std::unordered_set<Cheat>& cheats);

    int64_t calculateNumberOfCheatsSavingAtLeastX(
        const std::vector<std::vector<bool>>& wallMap,
        const Vector& start,
        const Vector& end,
        const int64_t& minTimeSave,
        const std::unordered_set<Cheat>& cheats);

    std::unordered_set<Cheat> cheatsUpTo2();

    std::unordered_set<Cheat> cheatsUpTo20();
}

template<>
struct std::hash<nightruby::aoc::day20::Cheat> {
    auto operator()(const nightruby::aoc::day20::Cheat &c) const -> size_t {
        return hash<Vector>()(c.move);
    }
};
