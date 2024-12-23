#include "helper.hpp"
#include "mcqd.h"

#include <bit>

#include "helper/map.hpp"
#include "helper/string.hpp"

nightruby::aoc::day23::State nightruby::aoc::day23::convertLine(const std::string& line, const State& state) {
    std::vector edges(state.edges);

    edges.push_back(line);
    
    return {.edges =  edges};
}

bool nightruby::aoc::day23::Node::operator==(const Node& o) const {
    return name == o.name;
}

int64_t nightruby::aoc::day23::CompleteGraph::size() const {
    return nodeNames.size();
}

std::string nightruby::aoc::day23::CompleteGraph::toString() const {
    std::vector ordered(nodeNames.begin(), nodeNames.end());
    std::ranges::sort(ordered);
    std::string str = ordered[0];
    for (int i = 1; i < ordered.size(); ++i) {
        str += ","+ordered[i];
    }
    return str;
}

bool nightruby::aoc::day23::CompleteGraph::operator==(const CompleteGraph& o) const {
    return toString() == o.toString();
}

std::unordered_map<std::string, nightruby::aoc::day23::Node*> nightruby::aoc::day23::createGraph(
    std::vector<std::string> edges) {
    std::unordered_map<std::string, Node*> graph;

    for (auto edge : edges) {
        auto edgeNodes = getMatchedGroups(edge, "([a-zA-Z]+)-([a-zA-Z]+)");

        Node* a = findOrLazy<std::string, Node*>(graph, edgeNodes[0], [&edgeNodes]{ return new Node{.name = edgeNodes[0]}; });
        Node* b = findOrLazy<std::string, Node*>(graph, edgeNodes[1], [&edgeNodes]{ return new Node{.name = edgeNodes[1]}; });

        a->connectedNodes.insert(b);
        b->connectedNodes.insert(a);
    
        graph.insert_or_assign(edgeNodes[0], a);
        graph.insert_or_assign(edgeNodes[1], b);
    }
    
    return graph;
}

int64_t nightruby::aoc::day23::count3NodeGraphs(std::unordered_map<std::string, Node*> graph) {
    std::unordered_set<CompleteGraph> treeNodeGraphs;
    
    for (auto [name, node] : graph) {
        if (!name.starts_with("t")) {
            continue;
        }

        for (auto connectedNode : node->connectedNodes) {
            for (auto twiceRemoved : connectedNode->connectedNodes) {
                if (twiceRemoved != node
                    && node->connectedNodes.contains(twiceRemoved)) {
                    treeNodeGraphs.insert(CompleteGraph({node->name, connectedNode->name, twiceRemoved->name}));
                }
            }
        }
    }
    
    return treeNodeGraphs.size();
}

nightruby::aoc::day23::CompleteGraph nightruby::aoc::day23::getBiggestCompleteGraph(
    std::unordered_map<std::string, Node*> graph) {

    // http://insilab.org/maxclique/;
    // Do the following:
    //   include the header file: #include "mcqd.h"
    //   provide adjacency matrix of the graph: bool **conn;
    //   provide the number of vertices of the graph (number of rows or columns of the adjacency matrix): int size;
    //   create the object: Maxclique m(conn, size);
    //   provide an empty array (and size) to which the maximum clique will be written: int *qmax; int qsize;
    //   run the maximum clique algorithm variant 1: m.mcq(qmax, qsize);
    //   or the maximum clique algorithm variant 2 (usually faster): m.mcqdyn(qmax, qsize);
    //   that's all. The maximum clique is now in the qmax array, and its size is in qsize.
    // For detailed example see mcqd.cpp file in the downloaded package.

    int nodeCount = graph.size();
    std::unordered_map<std::string, int> idxByName;
    std::unordered_map<int, std::string> nameByIdx;

    int idx = 0;
    for (auto [name, _] : graph) {
        idxByName.insert_or_assign(name, idx);
        nameByIdx.insert_or_assign(idx, name);
        idx++;
    }

    bool** adjMatrix = new bool*[nodeCount];
    for (int i=0; i<nodeCount; i++) {
        adjMatrix[i] = new bool[nodeCount]{false};
    }
    for (auto [name, node] : graph) {
        int aIdx = idxByName.at(name);
        for (auto connected : node->connectedNodes) {
            int bIdx = idxByName.at(connected->name);
            adjMatrix[aIdx][bIdx] = true;
        }
    }

    int *qmax;
    int qsize;
    
    Maxclique m(adjMatrix, nodeCount);
    m.mcqdyn(qmax, qsize);

    std::unordered_set<std::string> maxCliqueNodes;
    for (int i = 0; i < qsize; ++i) {
        maxCliqueNodes.insert(nameByIdx.at(qmax[i]));
    }
    return CompleteGraph(maxCliqueNodes);
}
