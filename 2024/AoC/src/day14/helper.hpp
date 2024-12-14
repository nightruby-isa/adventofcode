#pragma once

#include <string>
#include <vector>

namespace nightruby::aoc::day14 {
    struct Vector {
        int32_t x;
        int32_t y;

        Vector operator+(Vector a);

        Vector operator*(int32_t a);

        Vector operator/(int32_t a);
    };
    
    struct State {
        std::vector<std::pair<Vector, Vector>> robots;
    };

    State convertLine(const std::string& line, const State& state);

    std::vector<Vector> simulateRobots(std::vector<std::pair<Vector, Vector>> robots, Vector size, int32_t seconds);

    int32_t calcSafetyFactor(std::vector<Vector> robotPositions, Vector size);

    void simulateAndPrintSteps(std::vector<std::pair<Vector, Vector>> robots, Vector size, int32_t startSecond, int32_t endSecond);
}
