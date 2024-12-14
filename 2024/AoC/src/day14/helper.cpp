#include "helper.hpp"

#include <iostream>

#include "helper/string.hpp"

nightruby::aoc::day14::Vector nightruby::aoc::day14::Vector::operator+(Vector a) {
    return Vector(x+a.x, y+a.y);
}

nightruby::aoc::day14::Vector nightruby::aoc::day14::Vector::operator*(int32_t a) {
    return Vector(x*a, y*a);
}

nightruby::aoc::day14::Vector nightruby::aoc::day14::Vector::operator/(int32_t a) {
    return Vector(x/a, y/a);
}

nightruby::aoc::day14::State nightruby::aoc::day14::convertLine(const std::string& line, const State& state) {
    std::vector robotData = getMatchedGroups(line, "p=([0-9]+),([0-9]+) v=(-?[0-9]+),(-?[0-9]+)");

    std::vector robots(state.robots);

    robots.push_back({
        {std::stoi(robotData[0]), std::stoi(robotData[1])},
        {std::stoi(robotData[2]), std::stoi(robotData[3])}
    });
    
    return {.robots = robots};
}

std::vector<nightruby::aoc::day14::Vector> nightruby::aoc::day14::simulateRobots(std::vector<std::pair<Vector, Vector>> robots, Vector size, int32_t seconds) {
    std::vector<Vector> newRobotPositions;
    auto offset = size * seconds;
    
    for (auto robot : robots) {
        auto v = robot.second * seconds;
        auto offsetPos = robot.first + v + offset;
        auto np = Vector(offsetPos.x % size.x, offsetPos.y % size.y);
        newRobotPositions.push_back(np);
    }

    return newRobotPositions;
}

int32_t nightruby::aoc::day14::calcSafetyFactor(std::vector<Vector> robotPositions, Vector size) {
    // middle point since we have 0/0 so 10/10 will be 5/5 which is the middle of 11 by 11
    auto middle = (size + Vector(-1, -1)) / 2;

    int32_t f00 = 0,
            f01 = 0,
            f10 = 0,
            f11 = 0;
    
    for (auto pos : robotPositions) {
        if (pos.x < middle.x) {
            if (pos.y < middle.y) {
                f00++;
            } else if (pos.y > middle.y) {
                f01++;
            }
        } else if (pos.x > middle.x) {
            if (pos.y < middle.y) {
                f10++;
            } else if (pos.y > middle.y) {
                f11++;
            }
        }
    }
    
    return f00 * f01 * f10 * f11;
}

void nightruby::aoc::day14::simulateAndPrintSteps(
    std::vector<std::pair<Vector, Vector>> robots,
    Vector size,
    int32_t startSecond,
    int32_t endSecond) {
    for (int i = startSecond; i < endSecond; ++i) {
        auto posAfterI = simulateRobots(robots, size, i);

        std::vector picture(size.x, std::vector(size.y, false));

        for (auto pos : posAfterI) {
            picture[pos.x][pos.y] = true;
        }

        int32_t sparseRows = 0;
        
        for (int y = 0; y < size.y; ++y) {
            int32_t robotcount = 0;
            for (int x = 0; x < size.x; ++x) {
                if (picture[x][y]) {
                    robotcount++;
                }
            }
            if (robotcount < 4) {
                sparseRows++;
            }
        }
        
        if (sparseRows > 50) {
            std::cout << "Second " << i << ":\n";

            for (int y = 0; y < size.y; ++y) {
                for (int x = 0; x < size.x; ++x) {
                    std::cout << (picture[x][y] ? "X" : " ");
                }
                std::cout << "\n";
            }

            std::cout << "\n\n\n\n-------------------------------------------------------------------------------------------------------------\n-------------------------------------------------------------------------------------------------------------\n\n\n";
        }
    }
}
