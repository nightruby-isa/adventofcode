#pragma once

#include <string>
#include <unordered_set>
#include <vector>

#include "helper/math.hpp"

namespace nightruby::aoc::day18 {
    struct State {
        std::vector<Vector> bytePositions;
    };

    State convertLine(const std::string& line, const State& state);

    std::vector<Vector> astar(std::unordered_set<Vector> obstacles, Vector startPoint, Vector endPoint, int maxX, int maxY);

    Vector findFirstBlocking(std::vector<Vector> obstacles, Vector startPoint, Vector endPoint, int maxX, int maxY);
}
