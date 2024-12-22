#include "helper.hpp"

#include <unordered_set>

#include "helper/map.hpp"

nightruby::aoc::day20::State nightruby::aoc::day20::convertLine(const std::string& line, const State& state) {
    std::vector wallMap(state.wallMap);
    Vector s = state.startPoint;
    Vector e = state.endPoint;
    
    std::vector positions(line.begin(), line.end());
    std::vector<bool> mapLine(line.length());

    for (int i = 0; i < line.length(); ++i) {
        switch (positions[i]) {
            case '#':
                mapLine[i] = true;
            break;
            case '.':
                mapLine[i] = false;
            break;
            case 'S':
                mapLine[i] = false;
            s = {static_cast<int64_t>(wallMap.size()), i};
            break;
            case 'E':
                mapLine[i] = false;
            e = {static_cast<int64_t>(wallMap.size()), i};
            break;
        }
    }

    wallMap.push_back(mapLine);
    
    return {.wallMap = wallMap, .startPoint = s, .endPoint = e};
}

bool nightruby::aoc::day20::Cheat::operator==(const Cheat& o) const {
    return move == o.move && time == o.time;
}

std::unordered_map<int64_t, int64_t> nightruby::aoc::day20::calculateNumberOfCheatsByTimeSaved(
    const std::vector<std::vector<bool>>& wallMap,
    const Vector& start,
    const Vector& end,
    const std::unordered_set<Cheat>& cheats) {

    int64_t maxX = wallMap.size();
    int64_t maxY = wallMap[0].size();

    std::unordered_set<Vector> moveVectors = {
        {-1, 0},
        { 0, 1},
        { 1, 0},
        { 0,-1},
    };
    
    std::unordered_map<int64_t, int64_t> numberOfCheatsByTime;
    std::unordered_map<Vector, std::vector<int64_t>> cheatEndTimesByEndPoint;
    std::unordered_set<Vector> visited;

    int64_t time = 0;
    Vector curr = start;
    while(curr != end) {
        for (auto cheat : cheats) {
            auto endPoint = curr+cheat.move;
            if (endPoint.x >= 0 && endPoint.x < maxX
                && endPoint.y >= 0 && endPoint.y < maxY
                && !visited.contains(endPoint)
                && !wallMap[endPoint.x][endPoint.y]) {
                auto times = findOr(cheatEndTimesByEndPoint, endPoint, {});
                times.push_back(time + cheat.time); // 2 picosecond to account for cheat movement time.
                cheatEndTimesByEndPoint.insert_or_assign(endPoint, times);
            }
        }

        visited.insert(curr);

        // move now to also check cheat to the endPosition in the last loop. startPosition cannot be a cheat endPosition.
        time++;
        for (auto move : moveVectors) {
            auto next = curr+move;
            if (next.x >= 0 && next.x < maxX
                && next.y >= 0 && next.y < maxY
                && !visited.contains(next)
                && !wallMap[next.x][next.y]) {
                curr = next;
                break;
            }
        }

        if (cheatEndTimesByEndPoint.contains(curr)) {
            auto cheatEndTimes = cheatEndTimesByEndPoint.at(curr);
            for (auto cheatEndTime : cheatEndTimes) {
                auto timeSave = time - cheatEndTime;
                if (timeSave > 0) {
                    auto count = findOr(numberOfCheatsByTime, timeSave, 0LL);
                    numberOfCheatsByTime.insert_or_assign(timeSave, count+1);
                }
            }
            cheatEndTimesByEndPoint.erase(curr);
        }
    }
    
    return numberOfCheatsByTime;
}

int64_t nightruby::aoc::day20::calculateNumberOfCheatsSavingAtLeastX(
    const std::vector<std::vector<bool>>& wallMap,
    const Vector& start,
    const Vector& end,
    const int64_t& minTimeSave,
    const std::unordered_set<Cheat>& cheats) {
    auto amountByTime = calculateNumberOfCheatsByTimeSaved(wallMap, start, end, cheats);
    int64_t count = 0;
    for (auto [time, amount] : amountByTime) {
        if (time >= minTimeSave) {
            count+=amount;
        }
    }
    return count;
}

std::unordered_set<nightruby::aoc::day20::Cheat> nightruby::aoc::day20::cheatsUpTo2() {
    return {
        {{-2, 0}, 2},
        {{ 2, 0}, 2},
        {{ 0,-2}, 2},
        {{ 0, 2}, 2},
    };
}

std::unordered_set<nightruby::aoc::day20::Cheat> nightruby::aoc::day20::cheatsUpTo20() {
    // K....................
    // JK...................
    // IJK..................
    // HIJK.................
    // GHIJK................
    // FGHIJK...............
    // EFGHIJK..............
    // DEFGHIJK.............
    // CDEFGHIJK............
    // BCDEFGHIJK...........
    // ABCDEFGHIJK..........
    // 9ABCDEFGHIJK.........
    // 89ABCDEFGHIJK........
    // 789ABCDEFGHIJK.......
    // 6789ABCDEFGHIJK......
    // 56789ABCDEFGHIJK.....
    // 456789ABCDEFGHIJK....
    // 3456789ABCDEFGHIJK...
    // 23456789ABCDEFGHIJK..
    // 123456789ABCDEFGHIJK.
    // 0123456789ABCDEFGHIJK
    
    std::unordered_set<Cheat> cheats;
    const int maxTime = 20;

    for (int x = -maxTime; x <= maxTime; ++x) {
        for (int y = -maxTime; y <= maxTime; ++y) {
            const int time = abs(x) + abs(y);
            if (time <= maxTime && time > 1) {
                cheats.insert(Cheat({x, y}, time));
            }
        }
    }
        
        
    return cheats;
}
