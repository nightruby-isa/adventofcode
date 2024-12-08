#include "helper.hpp"

#include <functional>
#include <set>

#include "helper/map.hpp"

nightruby::aoc::day08::State nightruby::aoc::day08::convertLine(const std::string& line, const State& state) {
    std::vector frequencyNodeMap(state.frequencyNodeMap);

    const std::vector row(line.begin(), line.end());
    frequencyNodeMap.insert(frequencyNodeMap.end(), row);
    
    return { .frequencyNodeMap = frequencyNodeMap };
}

std::vector<std::vector<bool>> nightruby::aoc::day08::calcAntiNode(const std::vector<std::vector<char>>& frequencyNodeMap) {
    const int32_t maxX = frequencyNodeMap.size();
    const int32_t maxY = frequencyNodeMap[0].size();

    std::vector antiNodeMap(maxX, std::vector(maxY, false));
    std::unordered_map<char, std::set<std::vector<int32_t>>> positions;
    
    for (int x = 0; x < maxX; ++x) {
        for (int y = 0; y < maxY; ++y) {
            std::set<std::vector<int32_t>> existingPositions = findOr(positions, frequencyNodeMap[x][y], std::set<std::vector<int32_t>>());

            for (auto position : existingPositions) {
                const int32_t distX = position[0] - x;
                const int32_t distY = position[1] - y;

                const int32_t aX = position[0] + distX;
                const int32_t aY = position[1] + distY;
                if (aX >= 0 && aX < maxX && aY >= 0 && aY < maxY) {
                    antiNodeMap[aX][aY] = true;
                }

                const int32_t bX = x - distX;
                const int32_t bY = y - distY;
                if (bX >= 0 && bX < maxX && bY >= 0 && bY < maxY) {
                    antiNodeMap[bX][bY] = true;
                }
            }

            if (frequencyNodeMap[x][y] != '.') {
                existingPositions.insert({ x, y });
                positions.insert_or_assign(frequencyNodeMap[x][y], existingPositions);
            }
        }
    }

    return antiNodeMap;
}

std::vector<std::vector<bool>> nightruby::aoc::day08::calcAntiNodeWithResonance(const std::vector<std::vector<char>>& frequencyNodeMap) {
    const int32_t maxX = frequencyNodeMap.size();
    const int32_t maxY = frequencyNodeMap[0].size();

    std::vector antiNodeMap(maxX, std::vector(maxY, false));
    std::unordered_map<char, std::set<std::vector<int32_t>>> positions;
    
    for (int x = 0; x < maxX; ++x) {
        for (int y = 0; y < maxY; ++y) {
            std::set<std::vector<int32_t>> existingPositions = findOr(positions, frequencyNodeMap[x][y], std::set<std::vector<int32_t>>());

            for (auto position : existingPositions) {
                const int32_t distX = position[0] - x;
                const int32_t distY = position[1] - y;
                
                int32_t aX = position[0];
                int32_t aY = position[1];
                while(aX >= 0 && aX < maxX && aY >= 0 && aY < maxY) {
                    antiNodeMap[aX][aY] = true;
                    
                    aX = aX + distX;
                    aY = aY + distY;
                }

                int32_t bX = x;
                int32_t bY = y;
                while(bX >= 0 && bX < maxX && bY >= 0 && bY < maxY) {
                    antiNodeMap[bX][bY] = true;

                    bX = bX - distX;
                    bY = bY - distY;
                }
            }

            if (frequencyNodeMap[x][y] != '.') {
                existingPositions.insert({ x, y });
                positions.insert_or_assign(frequencyNodeMap[x][y], existingPositions);
            }
        }
    }

    return antiNodeMap;
}