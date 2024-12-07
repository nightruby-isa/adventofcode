#pragma once

#include <functional>
#include <string>
#include <vector>

namespace nightruby::aoc::day06 {
    const std::vector DirUp    { -1,  0 };
    const std::vector DirRight {  0,  1 };
    const std::vector DirDown  {  1,  0 };
    const std::vector DirLeft  {  0, -1 };
    
    
    struct State {
        std::vector<std::vector<bool>> map;
        std::vector<int32_t> startPosition;
    };

    State convertLine(const std::string& line, const State& state);

    std::vector<std::vector<bool>> paintWalkPath(
        const std::vector<std::vector<bool>>& map,
        const std::vector<int32_t>& startPosition,
        const std::vector<int32_t>& startDirection,
        const std::function<std::vector<int32_t>(std::vector<int32_t>)>& getNewDirection);

    std::vector<std::vector<bool>> paintNewObstaclePointsForLoop(
        std::vector<std::vector<bool>> map,
        std::vector<int32_t> startPosition,
        std::vector<int32_t> startDirection,
        std::function<std::vector<int32_t>(std::vector<int32_t>)> getNewDirection);

    std::vector<int32_t> turnRight(const std::vector<int32_t>& currentDirection);
}
