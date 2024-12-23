#pragma once

#include <set>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace nightruby::aoc::day23 {
    struct State {
        std::vector<std::string> edges;
    };

    State convertLine(const std::string& line, const State& state);
    
    struct Node {
        std::string name;
        std::unordered_set<Node*> connectedNodes;

        bool operator==(const Node&) const;
    };

    struct CompleteGraph {
        std::unordered_set<std::string> nodeNames;

        int64_t size() const;

        std::string toString() const;
        
        bool operator==(const CompleteGraph& o) const;
    };
    
    std::unordered_map<std::string, Node*> createGraph(std::vector<std::string> edges);

    int64_t count3NodeGraphs(std::unordered_map<std::string, Node*> graph);

    CompleteGraph getBiggestCompleteGraph(std::unordered_map<std::string, Node*> graph);
}

template<>
struct std::hash<nightruby::aoc::day23::Node> {
    auto operator()(const nightruby::aoc::day23::Node &n) const -> size_t {
        return hash<string>()(n.name);
    }
};

template<>
struct std::hash<nightruby::aoc::day23::CompleteGraph> {
    auto operator()(const nightruby::aoc::day23::CompleteGraph &cg) const -> size_t {
        return hash<string>()(cg.toString());
    }
};
