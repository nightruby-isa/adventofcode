#include "helper.hpp"

#include <queue>
#include <set>

#include "helper/string.hpp"

nightruby::aoc::day15::Vector nightruby::aoc::day15::Vector::operator+(Vector a) {
    return Vector(x+a.x, y+a.y);
}

nightruby::aoc::day15::Vector nightruby::aoc::day15::Vector::operator-(Vector a) {
    return Vector(x-a.x, y-a.y);
}

bool nightruby::aoc::day15::Vector::operator==(const Vector& a) const {
    return x==a.x && y == a.y;
}

nightruby::aoc::day15::State nightruby::aoc::day15::convertLine(const std::string& line, const State& state) {
    if (line.empty()) {
        return state;
    }
    
    if (matches(line, "[<>^v]+")) {
        std::vector mov(state.movements);
        mov.insert(mov.end(), line.begin(), line.end());
        return { .map = state.map, .robotPosition = state.robotPosition, .movements = mov };
    }

    std::vector map(state.map);

    map.push_back(std::vector(line.begin(), line.end()));

    auto robotY = firstMatch(line, "@");

    if (robotY == -1) {
        return { .map = map, .robotPosition = state.robotPosition, .movements = state.movements };
    }
    
    map[map.size()-1][robotY] = '.';
    const Vector robotPosition(map.size()-1, robotY);
    
    return { .map = map, .robotPosition = robotPosition, .movements = state.movements };
}

std::pair<std::vector<std::vector<char>>, nightruby::aoc::day15::Vector> nightruby::aoc::day15::simulateMovement(
    std::vector<std::vector<char>> map,
    Vector robot,
    std::vector<char> movements) {

    std::vector currentMap(map);
    
    Vector currentPosition(robot);
    
    for (auto mov : movements) {
        Vector direction;
        switch (mov) {
            case '^':
                direction = {-1,0};
                break;
            case '>':
                direction = {0,1};
                break;
            case 'v':
                direction = {1,0};
                break;
            case '<':
                direction = {0,-1};
                break;
            default: throw std::exception("unknown direction");
        }

        Vector firstPos = currentPosition + direction;
        if (currentMap[firstPos.x][firstPos.y] == '.') {
            currentPosition = firstPos;
            continue;
        }

        Vector nextPos = firstPos;

        while(currentMap[nextPos.x][nextPos.y] == 'O') {
            nextPos = nextPos + direction;
        }

        switch (currentMap[nextPos.x][nextPos.y]) {
            case '.':
                currentPosition = firstPos;
                currentMap[firstPos.x][firstPos.y] = '.';
                currentMap[nextPos.x][nextPos.y] = 'O';
                break;
            case '#': break;
            default: throw std::exception("impossible object");
        }
    }

    return {currentMap, currentPosition};
}

int64_t nightruby::aoc::day15::calcWarehouseGPS(std::vector<std::vector<char>> map) {
    int64_t gpsSum = 0;

    auto maxX = map.size();
    auto maxY = map[0].size();

    for (int64_t x = 0; x < maxX; ++x) {
        for (int64_t y = 0; y < maxY; ++y) {
            if (map[x][y] == 'O' || map[x][y] == '[') {
                gpsSum += 100*x + y;
            }
        }
    }

    return gpsSum;
}

std::pair<std::vector<std::vector<char>>, nightruby::aoc::day15::Vector> nightruby::aoc::day15::inflateWarehouse(
    std::vector<std::vector<char>> map,
    Vector robot) {
    Vector newRobot(robot.x, robot.y*2);

    int64_t sizeX = map.size();
    int64_t sizeYOld = map[0].size();
    
    std::vector newMap(sizeX, std::vector(sizeYOld*2, '.'));

    for (int x = 0; x < sizeX; ++x) {
        for (int y = 0; y < sizeYOld; ++y) {
            switch(map[x][y]) {
                case 'O':
                    newMap[x][y*2] = '[';
                    newMap[x][y*2 + 1] = ']';
                    break;
                case '#':
                    newMap[x][y*2] = '#';
                    newMap[x][y*2 + 1] = '#';
                    break;
                case '.': break;
                default: throw std::exception("illegal object");
            }
        }
    }
    
    return {newMap, newRobot};
}

std::pair<std::vector<std::vector<char>>, nightruby::aoc::day15::Vector> nightruby::aoc::day15::simulateWideWarehouse(
    std::vector<std::vector<char>> map,
    Vector robot,
    std::vector<char> movements) {

    std::vector currentMap(map);
    
    Vector currentPosition(robot);
    
    for (auto mov : movements) {
        Vector direction;
        switch (mov) {
            case '^':
                direction = {-1,0};
            break;
            case '>':
                direction = {0,1};
            break;
            case 'v':
                direction = {1,0};
            break;
            case '<':
                direction = {0,-1};
            break;
            default: throw std::exception("unknown direction");
        }

        Vector firstPos = currentPosition + direction;
        if (currentMap[firstPos.x][firstPos.y] == '.') {
            currentPosition = firstPos;
            continue;
        }

        if (direction.x == 0) {
            Vector nextPos = firstPos;
            
            while(currentMap[nextPos.x][nextPos.y] == '[' || currentMap[nextPos.x][nextPos.y] == ']') {
                nextPos = nextPos + direction;
            }

            switch (currentMap[nextPos.x][nextPos.y]) {
                case '.':
                    currentPosition = firstPos;
                    do {
                        const auto temp = nextPos - direction;
                        currentMap[nextPos.x][nextPos.y] = currentMap[temp.x][temp.y];
                        nextPos = temp;
                    } while (nextPos != firstPos);
                    currentMap[firstPos.x][firstPos.y] = '.';
                break;
                case '#': break;
                default: throw std::exception("impossible object");
            }
        } else {
            std::vector<Vector> checkPos;
            bool isBlocked = false;
            checkPos.push_back(currentPosition);
            
             while (!checkPos.empty() && !isBlocked) {
                std::vector<Vector> nextCheckPos;

                for (auto pos : checkPos) {
                    auto check = pos + direction;
                    switch (currentMap[check.x][check.y]) {
                        case '[':
                            nextCheckPos.push_back(check);
                            nextCheckPos.push_back({check.x, check.y+1});
                            break;
                        case ']':
                            nextCheckPos.push_back(check);
                            nextCheckPos.push_back({check.x, check.y-1});
                            break;
                        case '.':
                            break;
                        case '#':
                            isBlocked = true;
                            break;
                    }
                }
                checkPos = nextCheckPos;
            }

            if (!isBlocked) {
                currentPosition = firstPos;
                
                std::vector<std::pair<Vector, char>> moveChars;
                switch (currentMap[firstPos.x][firstPos.y]) {
                    case '[':
                        moveChars.push_back({firstPos+direction, '['});
                        moveChars.push_back({{firstPos.x+direction.x, firstPos.y+1}, ']'});
                        currentMap[firstPos.x][firstPos.y] = '.';
                        currentMap[firstPos.x][firstPos.y+1] = '.';
                        break;
                    case ']':
                        moveChars.push_back({{firstPos.x+direction.x, firstPos.y-1}, '['});
                        moveChars.push_back({firstPos+direction, ']'});
                        currentMap[firstPos.x][firstPos.y-1] = '.';
                        currentMap[firstPos.x][firstPos.y] = '.';
                        break;
                }
                
                do {
                    std::vector<std::pair<Vector, char>> nextMoveChars;
                    for (auto move : moveChars) {
                        switch (currentMap[move.first.x][move.first.y]) {
                            case '[':
                                nextMoveChars.push_back({move.first+direction, '['});
                                nextMoveChars.push_back({{move.first.x+direction.x, move.first.y+1}, ']'});
                                currentMap[move.first.x][move.first.y] = move.second;
                                currentMap[move.first.x][move.first.y+1] = '.';
                                break;
                            case ']':
                                nextMoveChars.push_back({{move.first.x+direction.x, move.first.y-1}, '['});
                                nextMoveChars.push_back({move.first+direction, ']'});
                                currentMap[move.first.x][move.first.y] = move.second;
                                currentMap[move.first.x][move.first.y-1] = '.';
                                break;
                            case '.':
                                currentMap[move.first.x][move.first.y] = move.second;
                                break;
                        }
                    }
                    moveChars = nextMoveChars;
                } while (!moveChars.empty());
            }
        }
    }

    return {currentMap, currentPosition};
}
