#include "helper.hpp"

#include <queue>
#include <set>
#include <unordered_map>
#include <unordered_set>

nightruby::aoc::day16::State nightruby::aoc::day16::convertLine(const std::string& line, const State& state) {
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

struct Node {
    Vector pos;
    Node* prev;
    Vector dir;
    int cost;

    bool operator==(const Node&) const;
};

bool Node::operator==(const Node& o) const {
    return pos == o.pos;
}

template<>
struct std::hash<Node> {
    auto operator()(const Node &node) const -> size_t {
        return hash<Vector>()(node.pos);
    }
};

std::pair<std::vector<nightruby::aoc::day16::Action>, int> nightruby::aoc::day16::astar(
    std::vector<std::vector<bool>> wallMap,
    Vector startPoint,
    Vector endPoint,
    Vector startDirection,
    int turnCost) {

    struct CompareNode {
        bool operator()(const Node* t1, const Node* t2) {
            return t1->cost > t2->cost;
        }
    };
    
    std::unordered_set<Node> closedList;
    std::priority_queue<Node*, std::vector<Node*>, CompareNode> openList;

    auto startNode = new Node(startPoint, nullptr, startDirection, 0);
    openList.push(startNode);

    while (!openList.empty()) {
        auto currentNode = openList.top();
        openList.pop();

        if (currentNode->pos == endPoint) {
            auto pathNode = currentNode;
            std::vector<Action> actions;
            while(pathNode->prev != nullptr) {
                actions.push_back(Move);
                if(pathNode->dir != pathNode->prev->dir) {
                    actions.push_back(Turn);
                }
                pathNode = pathNode->prev;
            }
            actions.push_back(Move);
            std::ranges::reverse(actions);
            return {actions, currentNode->cost};
        }

        if (closedList.contains(*currentNode)) continue;
        
        closedList.insert(*currentNode);

        auto dir = currentNode->dir;
        auto nextPos = currentNode->pos + dir;
        if (!wallMap[nextPos.x][nextPos.y]) {
            auto next = new Node(nextPos, currentNode, dir, currentNode->cost+1);
            if (!closedList.contains(*next)) {
                openList.push(next);
            }
        }

        dir = {dir.y, dir.x};
        nextPos = currentNode->pos + dir;
        if (!wallMap[nextPos.x][nextPos.y]) {
            auto next = new Node(nextPos, currentNode, dir, currentNode->cost+1+turnCost);
            if (!closedList.contains(*next)) {
                openList.push(next);
            }
        }

        dir = dir.invert();
        nextPos = currentNode->pos + dir;
        if (!wallMap[nextPos.x][nextPos.y]) {
            auto next = new Node(nextPos, currentNode, dir, currentNode->cost+1+turnCost);
            if (!closedList.contains(*next)) {
                openList.push(next);
            }
        }
    }

    throw std::exception("no path found");
}

struct DNode {
    Vector pos;
    std::unordered_set<DNode*> prev;
    int cost;

    bool operator==(const Node&) const;
};

bool DNode::operator==(const Node& o) const {
    return pos == o.pos;
}

template<>
struct std::hash<DNode> {
    auto operator()(const Node &node) const -> size_t {
        return hash<Vector>()(node.pos);
    }
};

nightruby::aoc::day16::DijkstraResult nightruby::aoc::day16::dijkstra(
    std::vector<std::vector<bool>> wallMap,
    Vector startPoint,
    Vector endPoint,
    Vector startDirection,
    int turnCost) {
    std::unordered_set<Node> uniquePathNodes;

    int64_t pathCost = -1;
    int64_t pathLength = -1;
    int64_t possibleShortestPaths = 0;
    
    struct CompareNode {
        // true means t2 is next
        bool operator()(const Node* t1, const Node* t2) {
            return t1->cost > t2->cost;
        }
    };
    
    std::unordered_set<Node> visited;
    std::priority_queue<Node*, std::vector<Node*>, CompareNode> unvisited;

    auto startNode = new Node(startPoint, nullptr, startDirection, 0);
    unvisited.push(startNode);

    while (!unvisited.empty()) {
        auto currentNode = unvisited.top();
        unvisited.pop();

        if (currentNode->pos == endPoint) {
            auto pathNode = currentNode;
            std::vector<Action> actions;
            while(pathNode->prev != nullptr) {
                actions.push_back(Move);
                if(pathNode->dir != pathNode->prev->dir) {
                    actions.push_back(Turn);
                }
                pathNode = pathNode->prev;
            }
            actions.push_back(Move);
            std::ranges::reverse(actions);
            // return {actions, currentNode->cost};
        }

        if (visited.contains(*currentNode)) continue;
        
        visited.insert(*currentNode);

        auto dir = currentNode->dir;
        auto nextPos = currentNode->pos + dir;
        if (!wallMap[nextPos.x][nextPos.y]) {
            auto next = new Node(nextPos, currentNode, dir, currentNode->cost+1);
            if (!visited.contains(*next)) {
                unvisited.push(next);
            }
        }

        dir = {dir.y, dir.x};
        nextPos = currentNode->pos + dir;
        if (!wallMap[nextPos.x][nextPos.y]) {
            auto next = new Node(nextPos, currentNode, dir, currentNode->cost+1+turnCost);
            if (!visited.contains(*next)) {
                unvisited.push(next);
            }
        }

        dir = dir.invert();
        nextPos = currentNode->pos + dir;
        if (!wallMap[nextPos.x][nextPos.y]) {
            auto next = new Node(nextPos, currentNode, dir, currentNode->cost+1+turnCost);
            if (!visited.contains(*next)) {
                unvisited.push(next);
            }
        }
    }

    std::unordered_set<Vector> uniquePathPositions(uniquePathNodes.size());
    for (auto node : uniquePathNodes) {
        uniquePathPositions.insert(node.pos);
    }
    return {possibleShortestPaths, pathLength, pathCost, uniquePathPositions};
}
