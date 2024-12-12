#include "helper.hpp"

#include <queue>

nightruby::aoc::day12::State nightruby::aoc::day12::convertLine(const std::string& line, const State& state) {
    std::vector map(state.map);

    map.insert(map.end(), std::vector(line.begin(), line.end()));

    return {.map = map};
}

std::vector<nightruby::aoc::day12::Region> nightruby::aoc::day12::getRegions(
    const std::vector<std::vector<char>>& map) {
    std::unordered_map<char, std::set<std::vector<int32_t>>> plotsByPlant;

    for (int x = 0; x < map.size(); ++x) {
        for (int y = 0; y < map[0].size(); ++y) {
            auto regionId = map[x][y];
            if (!plotsByPlant.contains(regionId)) {
                plotsByPlant[regionId] = std::set<std::vector<int32_t>>();
            }
            plotsByPlant[regionId].insert({x, y});
        }
    }

    std::vector<Region> regions;

    for (auto [plant, plots] : plotsByPlant) {
        std::set toCheck(plots);

        while(!toCheck.empty()) {
            std::set<std::vector<int32_t>> contained;
            std::queue<std::vector<int32_t>> checking;
            auto elementToCheck = toCheck.extract(toCheck.begin()).value();
            checking.push(elementToCheck);

            while(!checking.empty()) {
                auto plot = checking.front();
                checking.pop();
                contained.insert(plot);

                std::vector<std::vector<int32_t>> possiblePlots = {
                    {plot[0]-1, plot[1]  },
                    {plot[0]  , plot[1]+1},
                    {plot[0]+1, plot[1]  },
                    {plot[0]  , plot[1]-1},
                };
                for (auto possiblePlot : possiblePlots) {
                    if (toCheck.contains(possiblePlot)) {
                        checking.push(possiblePlot);
                        toCheck.erase(possiblePlot);
                    }
                }
            }

            regions.insert(regions.end(), Region{plant, contained});
        }
    }
    
    return regions;
}

int32_t nightruby::aoc::day12::calculateRegionPrice(const Region& region) {
    auto regionPlots = region.plots;
    int32_t area = regionPlots.size();
    int32_t perimeter = 0;

    for (auto plot : regionPlots) {
        if (!regionPlots.contains({plot[0]-1, plot[1]  })) { perimeter++; }
        if (!regionPlots.contains({plot[0]  , plot[1]+1})) { perimeter++; }
        if (!regionPlots.contains({plot[0]+1, plot[1]  })) { perimeter++; }
        if (!regionPlots.contains({plot[0]  , plot[1]-1})) { perimeter++; }
    }

    return area * perimeter;
}

int32_t nightruby::aoc::day12::calculateRegionPriceBulk(const Region& region) {
    auto regionPlots = region.plots;
    int32_t area = regionPlots.size();

    std::set<std::vector<int32_t>> topBorder;
    std::set<std::vector<int32_t>> rightBorder;
    std::set<std::vector<int32_t>> bottomBorder;
    std::set<std::vector<int32_t>> leftBorder;

    for (auto plot : regionPlots) {
        if (!regionPlots.contains({plot[0]-1, plot[1]  })) { topBorder.insert(plot); }
        if (!regionPlots.contains({plot[0]  , plot[1]+1})) { rightBorder.insert(plot); }
        if (!regionPlots.contains({plot[0]+1, plot[1]  })) { bottomBorder.insert(plot); }
        if (!regionPlots.contains({plot[0]  , plot[1]-1})) { leftBorder.insert(plot); }
    }

    int32_t sides = 0;
        
    while (!topBorder.empty()) {
        auto el = topBorder.extract(topBorder.begin()).value();
        int32_t x = el[0];
        int32_t y = el[1];

        sides++;

        int32_t tY = y+1;
        while(topBorder.contains({x, tY})) {
            topBorder.erase({x, tY});
            tY++;
        }
        tY = y-1;
        while(topBorder.contains({x, tY})) {
            topBorder.erase({x, tY});
            tY--;
        }
    }

    while (!rightBorder.empty()) {
        auto el = rightBorder.extract(rightBorder.begin()).value();
        int32_t x = el[0];
        int32_t y = el[1];

        sides++;

        int32_t tX = x+1;
        while(rightBorder.contains({tX, y})) {
            rightBorder.erase({tX, y});
            tX++;
        }
        tX = x-1;
        while(rightBorder.contains({tX, y})) {
            rightBorder.erase({tX, y});
            tX--;
        }
    }

    while (!bottomBorder.empty()) {
        auto el = bottomBorder.extract(bottomBorder.begin()).value();
        int32_t x = el[0];
        int32_t y = el[1];

        sides++;

        int32_t tY = y+1;
        while(bottomBorder.contains({x, tY})) {
            bottomBorder.erase({x, tY});
            tY++;
        }
        tY = y-1;
        while(bottomBorder.contains({x, tY})) {
            bottomBorder.erase({x, tY});
            tY--;
        }
    }

    while (!leftBorder.empty()) {
        auto el = leftBorder.extract(leftBorder.begin()).value();
        int32_t x = el[0];
        int32_t y = el[1];

        sides++;

        int32_t tX = x+1;
        while(leftBorder.contains({tX, y})) {
            leftBorder.erase({tX, y});
            tX++;
        }
        tX = x-1;
        while(leftBorder.contains({tX, y})) {
            leftBorder.erase({tX, y});
            tX--;
        }
    }
    
    return area * sides;
}

int32_t nightruby::aoc::day12::calculateSummedPrice(const std::vector<Region>& regions) {
    int32_t price = 0;
    for (auto plots : regions) {
        price += calculateRegionPrice(plots);
    }
    return price;
}

int32_t nightruby::aoc::day12::calculateSummedPriceBulk(const std::vector<Region>& regions) {
    int32_t price = 0;
    for (auto plots : regions) {
        price += calculateRegionPriceBulk(plots);
    }
    return price;
}
