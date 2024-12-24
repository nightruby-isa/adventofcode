#pragma once

#include <string>
#include <functional>
#include <unordered_set>

namespace nightruby::aoc::day24 {
    struct State {
        std::vector<std::string> plans;
    };

    State convertLine(const std::string& line, const State& state);

    bool AND(bool a, bool b);
    bool OR(bool a, bool b);
    bool XOR(bool a, bool b);

    struct Gate {
        std::string name;

        bool isCalculated = false;
        bool value = false;

        std::function<bool(bool, bool)> operation;

        Gate* inputA;
        Gate* inputB;

        bool operator==(const Gate&) const;
        
        bool getValue();
    };

    std::unordered_set<Gate*> createGateStructure(std::vector<std::string> plan);

    uint64_t getCombinedGateOutput(std::unordered_set<Gate*> gates);
}

template<>
struct std::hash<nightruby::aoc::day24::Gate> {
    auto operator()(const nightruby::aoc::day24::Gate &g) const -> size_t {
        return hash<string>()(g.name);
    }
};