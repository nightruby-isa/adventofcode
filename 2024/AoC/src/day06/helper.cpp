#include "helper.hpp"

#include <iostream>
#include <set>

#include "helper/string.hpp"

nightruby::aoc::day06::State nightruby::aoc::day06::convertLine(const std::string& line, const State& state) {
    std::vector map(state.map);
    std::vector<int32_t> startPosition = state.startPosition;

    // current size used since currentLine index is not yet present
    int32_t linePos = map.size();

    std::vector<bool> mapLine;    
    for (int i = 0; i < line.length(); ++i) {
        auto object = line[i];
        
        bool isOccupied = false;

        switch (object) {
            case '#': isOccupied = true; break;
            case '^': startPosition = { linePos, i }; break;
        }
        
        mapLine.insert(mapLine.end(), isOccupied);
    }

    map.insert(map.end(), mapLine);
    
    return {
        .map = map,
        .startPosition = startPosition
    };
}

std::vector<std::vector<bool>> nightruby::aoc::day06::paintWalkPath(
    const std::vector<std::vector<bool>>& map,
    const std::vector<int32_t>& startPosition,
    const std::vector<int32_t>& startDirection,
    const std::function<std::vector<int32_t>(std::vector<int32_t>)>& getNewDirection) {

    int32_t maxX = map.size();
    int32_t maxY = map[0].size();
    
    std::vector path(maxX, std::vector(maxY, false));
    
    std::vector currentPos(startPosition);
    std::vector currentDirection(startDirection);

    while(true) {
        path[currentPos[0]][currentPos[1]] = true;
        
        std::vector nextPosition = { currentPos[0] + currentDirection[0], currentPos[1] + currentDirection[1] };

        if (nextPosition[0] < 0
            || nextPosition[0] >= maxX
            || nextPosition[1] < 0
            || nextPosition[1] >= maxY) {
            return path;
        }

        if (map[nextPosition[0]][nextPosition[1]]) {
            currentDirection = getNewDirection(currentDirection);
        } else {
            currentPos = nextPosition;
        }
    }
}

std::vector<std::vector<bool>> nightruby::aoc::day06::paintNewObstaclePointsForLoop(
    std::vector<std::vector<bool>> map,
    std::vector<int32_t> startPosition,
    std::vector<int32_t> startDirection,
    std::function<std::vector<int32_t>(std::vector<int32_t>)> getNewDirection) {

    int32_t maxX = map.size();
    int32_t maxY = map[0].size();

    std::vector obstaclesPoints(maxX, std::vector(maxY, false));
    std::vector path(maxX, std::vector(maxY, std::set<std::vector<int32_t>>()));
    
    std::vector currentPos(startPosition);
    std::vector currentDirection(startDirection);
    
    while(true) {
        path[currentPos[0]][currentPos[1]].insert(currentDirection);

        std::vector nextPosition = { currentPos[0] + currentDirection[0], currentPos[1] + currentDirection[1] };

        if (nextPosition[0] < 0
            || nextPosition[0] >= maxX
            || nextPosition[1] < 0
            || nextPosition[1] >= maxY) {
            return obstaclesPoints;
        }

        std::vector nextDirection = getNewDirection(currentDirection);

        if (map[nextPosition[0]][nextPosition[1]]) {
            currentDirection = nextDirection;
        } else {
            if (path[nextPosition[0]][nextPosition[1]].empty()) {
                bool isInLoop = false;

                std::vector loopDir = nextDirection;
                std::vector loopPos = currentPos;
                std::vector loopPath(maxX, std::vector(maxY, std::set<std::vector<int32_t>>()));

                while(true) {
                    loopPath[loopPos[0]][loopPos[1]].insert(loopDir);
                
                    std::vector loopNextPos = { loopPos[0] + loopDir[0], loopPos[1] + loopDir[1] };
            
                    if (loopNextPos[0] < 0
                        || loopNextPos[0] >= maxX
                        || loopNextPos[1] < 0
                        || loopNextPos[1] >= maxY) {
                        break;
                        }

                    if (loopPath[loopNextPos[0]][loopNextPos[1]].contains(loopDir)) {
                        isInLoop = true;
                        break;
                    }

                    // next position is blocked now
                    if (map[loopNextPos[0]][loopNextPos[1]] || loopNextPos == nextPosition) {
                        loopDir = getNewDirection(loopDir);
                    } else {
                        loopPos = loopNextPos;
                    }
                }

                if (isInLoop) {
                    obstaclesPoints[nextPosition[0]][nextPosition[1]] = true;
                }
            }
            
            currentPos = nextPosition;
        }
    }
}

std::vector<int32_t> nightruby::aoc::day06::turnRight(const std::vector<int32_t>& currentDirection) {
    if (currentDirection == DirUp) {
        return DirRight;
    }
    if (currentDirection == DirRight) {
        return DirDown;
    }
    if (currentDirection == DirDown) {
        return DirLeft;
    }
    if (currentDirection == DirLeft) {
        return DirUp;
    }

    throw std::exception("illegal direction");
}
