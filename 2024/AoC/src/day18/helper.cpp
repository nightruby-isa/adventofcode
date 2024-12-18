#include "helper.hpp"

#include <queue>
#include <unordered_set>

#include "helper/string.hpp"

nightruby::aoc::day18::State nightruby::aoc::day18::convertLine(const std::string& line, const State& state) {
    auto position = getMatchedGroups(line, "([0-9]+),([0-9]+)");

    auto bytePositions(state.bytePositions);

    bytePositions.push_back({std::stol(position[0]), std::stol(position[1])});
    
    return {.bytePositions = bytePositions};
}

namespace nightruby::aoc::day18 {
    struct Node {
        Vector pos;
        Node* prev;
        int cost;

        bool operator==(const Node&) const;
    };

    bool Node::operator==(const Node& o) const {
        return pos == o.pos;
    }
}
template<>
    struct std::hash<nightruby::aoc::day18::Node> {
    auto operator()(const nightruby::aoc::day18::Node &node) const -> size_t {
        return hash<Vector>()(node.pos);
    }
};

std::vector<Vector> nightruby::aoc::day18::astar(
    std::unordered_set<Vector> obstacles,
    Vector startPoint,
    Vector endPoint,
    int maxX,
    int maxY) {

    struct CompareNode {
        bool operator()(const Node* t1, const Node* t2) {
            return t1->cost > t2->cost;
        }
    };

    std::vector adjacents = {
        Vector( 1, 0),
        Vector( 0, 1),
        Vector(-1, 0),
        Vector( 0,-1)
    };
    
    std::unordered_set<Node> closedList;
    std::priority_queue<Node*, std::vector<Node*>, CompareNode> openList;

    auto startNode = new Node(startPoint, nullptr, 0);
    openList.push(startNode);

    while (!openList.empty()) {
        auto currentNode = openList.top();
        openList.pop();

        if (currentNode->pos == endPoint) {
            auto pathNode = currentNode;
            std::vector<Vector> path;
            while(pathNode != nullptr) {
                path.push_back(pathNode->pos);
                pathNode = pathNode->prev;
            }
            std::ranges::reverse(path);
            return path;
        }

        if (closedList.contains(*currentNode)) continue;
        
        closedList.insert(*currentNode);

        for (auto adj : adjacents) {
            auto nextPos = currentNode->pos + adj;
            if (nextPos.x < 0 || nextPos.x > maxX || nextPos.y < 0 || nextPos.y > maxY) continue;
            if (obstacles.contains(nextPos)) continue;
            
            auto next = new Node(nextPos, currentNode, currentNode->cost+1);
            if (!closedList.contains(*next)) {
                openList.push(next);
            }
        }
    }

    throw std::exception("no path found");
}

Vector nightruby::aoc::day18::findFirstBlocking(
    std::vector<Vector> obstacles,
    Vector startPoint,
    Vector endPoint,
    int maxX,
    int maxY) {

    int maxCheck = obstacles.size()-1;
    int minCheck = 0;

    int curr = obstacles.size() / 2;
    int prev = 0;
    bool prevHasPath = true;

    while (maxCheck - minCheck > 1) {
        std::unordered_set<Vector> startObstacles;
        for (int i = 0; i <= curr; ++i) {
            startObstacles.insert(obstacles[i]);
        }

        bool hasPath = true;
        try {
            astar(startObstacles, startPoint, endPoint, maxX, maxY);
        } catch (std::exception&) {
            hasPath = false;
        }

        if (hasPath != prevHasPath && abs(curr-prev) == 1) {
            return hasPath
                ? obstacles[prev]
                : obstacles[curr];
        }

        prev = curr;
        prevHasPath = hasPath;
        if (hasPath) {
            minCheck = curr;
            curr = curr + (maxCheck-minCheck)/2;
        } else {
            maxCheck = curr;
            curr = curr - (maxCheck-minCheck)/2;
        }
    }

    // maxCheck is always failing or last in list and all are possible
    return obstacles[maxCheck];
}
