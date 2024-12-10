#include "helper.hpp"

#include <queue>
#include <set>

#include "helper/vector.hpp"

nightruby::aoc::day10::State nightruby::aoc::day10::convertLine(const std::string& line, const State& state) {
    std::vector topographicalMap(state.topographicalMap);

    topographicalMap.insert(
        topographicalMap.end(),
        map<char, int32_t>(std::vector(line.begin(), line.end()), [](char c) { return c - '0'; }));
    
    return { .topographicalMap = topographicalMap };
}

std::vector<std::vector<int32_t>> nightruby::aoc::day10::scoreTrails(
    std::vector<std::vector<int32_t>> topographicalMap) {
    int32_t maxX = topographicalMap.size();
    int32_t maxY = topographicalMap[0].size();

    std::vector gradeMap(maxX, std::vector(maxY, 0));
    
    for (int32_t x = 0; x < maxX; ++x) {
        for (int32_t y = 0; y < maxY; ++y) {
            if (topographicalMap[x][y] != 0) {
                continue;
            }

            int32_t grade = 0;

            const std::vector start = {x,y};
            std::set<std::vector<int32_t>> checked;
            std::queue<std::vector<int32_t>> check;
            check.push(start);

            while(!check.empty()) {
                std::vector<int32_t> current = check.front();
                check.pop();

                if (checked.contains(current)) {
                    continue;
                }
                checked.insert(current);
                int32_t val = topographicalMap[current[0]][current[1]];

                if (val == 9) {
                    grade++;
                    continue;
                }
                
                if (current[0] - 1 >= 0 && val + 1 == topographicalMap[current[0] - 1][current[1]]) {
                    check.push({current[0] - 1, current[1]});
                }

                if (current[0] + 1 < maxX && val + 1 == topographicalMap[current[0] + 1][current[1]]) {
                    check.push({current[0] + 1, current[1]});
                }

                if (current[1] - 1 >= 0 && val + 1 == topographicalMap[current[0]][current[1] - 1]) {
                    check.push({current[0], current[1] - 1});
                }

                if (current[1] + 1 < maxY && val + 1 == topographicalMap[current[0]][current[1] + 1]) {
                    check.push({current[0], current[1] + 1});
                }
            }

            gradeMap[x][y] = grade;
        }
    }

    return gradeMap;
}

std::vector<std::vector<int32_t>> nightruby::aoc::day10::rateTrails(
    std::vector<std::vector<int32_t>> topographicalMap) {
    int32_t maxX = topographicalMap.size();
    int32_t maxY = topographicalMap[0].size();

    std::vector gradeMap(maxX, std::vector(maxY, 0));
    
    for (int32_t x = 0; x < maxX; ++x) {
        for (int32_t y = 0; y < maxY; ++y) {
            if (topographicalMap[x][y] != 0) {
                continue;
            }

            int32_t grade = 0;

            const std::vector start = {x,y};
            std::set<std::vector<int32_t>> checked;
            std::queue<std::vector<int32_t>> check;
            check.push(start);

            while(!check.empty()) {
                std::vector<int32_t> current = check.front();
                check.pop();

                int32_t val = topographicalMap[current[0]][current[1]];

                if (val == 9) {
                    grade++;
                    continue;
                }
                
                if (current[0] - 1 >= 0 && val + 1 == topographicalMap[current[0] - 1][current[1]]) {
                    check.push({current[0] - 1, current[1]});
                }

                if (current[0] + 1 < maxX && val + 1 == topographicalMap[current[0] + 1][current[1]]) {
                    check.push({current[0] + 1, current[1]});
                }

                if (current[1] - 1 >= 0 && val + 1 == topographicalMap[current[0]][current[1] - 1]) {
                    check.push({current[0], current[1] - 1});
                }

                if (current[1] + 1 < maxY && val + 1 == topographicalMap[current[0]][current[1] + 1]) {
                    check.push({current[0], current[1] + 1});
                }
            }

            gradeMap[x][y] = grade;
        }
    }

    return gradeMap;
}
