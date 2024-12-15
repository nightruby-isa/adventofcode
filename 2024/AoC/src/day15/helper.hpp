#pragma once

#include <string>
#include <vector>

namespace nightruby::aoc::day15 {
    struct Vector {
        int64_t x;
        int64_t y;

        Vector operator+(Vector a);
        Vector operator-(Vector a);

        bool operator==(const Vector& a) const;
    };

    struct State {
        std::vector<std::vector<char>> map;
        Vector robotPosition;
        std::vector<char> movements;
    };

    State convertLine(const std::string& line, const State& state);

    std::pair<std::vector<std::vector<char>>, Vector> simulateMovement(std::vector<std::vector<char>> map, Vector robot, std::vector<char> movements);

    int64_t calcWarehouseGPS(std::vector<std::vector<char>> map);

    std::pair<std::vector<std::vector<char>>, Vector> inflateWarehouse(std::vector<std::vector<char>> map, Vector robot);
    
    std::pair<std::vector<std::vector<char>>, Vector> simulateWideWarehouse(std::vector<std::vector<char>> map, Vector robot, std::vector<char> movements);
}
