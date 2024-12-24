#include "helper.hpp"

#include <queue>

#include "helper/string.hpp"

nightruby::aoc::day24::State nightruby::aoc::day24::convertLine(const std::string& line, const State& state) {
    if (line.empty()) {
        return state;
    }

    std::vector plans(state.plans);
    plans.push_back(line);
    return {.plans = plans};
}

bool nightruby::aoc::day24::AND(bool a, bool b) {
    return a && b;
}
bool nightruby::aoc::day24::OR(bool a, bool b) {
    return a || b;
}
bool nightruby::aoc::day24::XOR(bool a, bool b) {
    return a ? !b : b;
}

bool nightruby::aoc::day24::Gate::operator==(const Gate& o) const {
    return name == o.name;
}

bool nightruby::aoc::day24::Gate::getValue() {
    if (isCalculated) {
        return value;
    }

    value = operation(inputA->getValue(), inputB->getValue());

    isCalculated = true;
    return value;
}

std::unordered_set<nightruby::aoc::day24::Gate*> nightruby::aoc::day24::createGateStructure(
    std::vector<std::string> plan) {
    std::unordered_map<std::string, Gate*> gatesByName;
    std::unordered_set<Gate*> gates;

    std::queue<std::string> entriesToDo;
    for (auto planEntry : plan) {
        entriesToDo.push(planEntry);
    }
    
    while(!entriesToDo.empty()) {
        auto entry = entriesToDo.front();
        entriesToDo.pop();

        // eg. x00: 1
        auto fixValues = getMatchedGroups(entry, "([a-z0-9]+): ([01])");
        if (!fixValues.empty()) {
            auto newGate = new Gate{
                .name = fixValues[0],
                .isCalculated = true,
                .value = (fixValues[1] == "1")
            };
            gatesByName.insert_or_assign(newGate->name, newGate);
            gates.insert(newGate);

            continue;
        }

        // eg. x02 OR y02 -> z02
        auto connection = getMatchedGroups(entry, "([a-z0-9]+) ([A-Z]+) ([a-z0-9]+) -> ([a-z0-9]+)");
        if (!gatesByName.contains(connection[0]) || !gatesByName.contains(connection[2])) {
            entriesToDo.push(entry);
            continue;
        }

        auto inputA = gatesByName.at(connection[0]);
        auto inputB = gatesByName.at(connection[2]);

        std::function<bool(bool, bool)> operation;
        std::string opCode = connection[1];
        if (opCode == "AND") {
            operation = AND;
        } else if (opCode == "XOR") {
            operation = XOR;
        } else if (opCode == "OR") {
            operation = OR;
        }

        auto newGate = new Gate {
            .name = connection[3],
            .operation = operation,
            .inputA = inputA,
            .inputB = inputB
        };

        gatesByName.insert_or_assign(newGate->name, newGate);
        gates.insert(newGate);
    }

    return gates;
}

uint64_t nightruby::aoc::day24::getCombinedGateOutput(std::unordered_set<Gate*> gates) {
    uint64_t output = 0;

    for (auto gate : gates) {
        if (gate->name.starts_with("z")) {
            auto value = gate->getValue();
            if (value) {
                auto matches = getMatchedGroups(gate->name, "z([0-9]+)");
                auto offset = std::stol(matches[0]);
                output = output | (0x1ULL<<offset);
            }
        }
    }
    
    return output;
}
