#pragma once

#include <string>
#include <unordered_set>
#include <vector>

#include "helper/math.hpp"

namespace nightruby::aoc::day16 {
    struct State {
        std::vector<std::vector<bool>> wallMap;
        Vector startPoint;
        Vector endPoint;
    };

    enum Action { Move, Turn };

    struct DijkstraResult {
        int64_t possibleShortestPaths;
        int64_t pathLength;
        int64_t pathCost;
        std::unordered_set<Vector> uniquePathPositions;
    };
    
    State convertLine(const std::string& line, const State& state);

    std::pair<std::vector<Action>, int> astar(std::vector<std::vector<bool>> wallMap, Vector startPoint, Vector endPoint, Vector startDirection, int turnCost);
    
    DijkstraResult dijkstra(std::vector<std::vector<bool>> wallMap, Vector startPoint, Vector endPoint, Vector startDirection, int turnCost);
}
