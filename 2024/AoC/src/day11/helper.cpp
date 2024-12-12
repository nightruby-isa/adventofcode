#include "helper.hpp"

#include <future>
#include <iostream>

#include "helper/string.hpp"
#include "helper/vector.hpp"

nightruby::aoc::day11::State nightruby::aoc::day11::convertLine(const std::string& line, const State& state) {
    const std::vector stoneTexts = splitVector(line, " ");
    std::vector stones = mapToLong(stoneTexts);
    
    return { .stones = stones };
}

std::pair<bool, std::vector<int64_t>> nightruby::aoc::day11::tryZeroToOne(const int64_t& in) {
    auto shouldConvert = in == 0;
    return { shouldConvert, {shouldConvert ? 1 : in }};
}
std::pair<bool, std::vector<int64_t>> nightruby::aoc::day11::trySplit(const int64_t& in) {
    const auto text = std::to_string(in);
    auto shouldApply = text.length() % 2 == 0;
    std::vector<int64_t> out;
    if (shouldApply) {
        const auto split = text.length()/2;
        out = { std::stoll(text.substr(0, split)), std::stoll(text.substr(split, split)) };
    } else {
        out = {in};
    }
    return {shouldApply, out};
}
std::pair<bool, std::vector<int64_t>> nightruby::aoc::day11::doMultiplication(const int64_t& in) {
    return { true, { in*2024 } };
}

std::vector<int64_t> nightruby::aoc::day11::modifyStones(
    const std::vector<int64_t>& stones,
    const std::vector<std::function<std::pair<bool, std::vector<int64_t>>(const int64_t&)>>& modificationRules) {
    int32_t amountOfStones = stones.size();
    std::vector<int64_t> ret;

    for (int i = 0; i < amountOfStones; ++i) {
        int64_t stone = stones[i];
        bool appliedAnyModifier = false;
        for (auto modificationRule : modificationRules) {
            auto modRes = modificationRule(stone);
            if (modRes.first) {
                ret.insert(ret.end(), modRes.second.begin(), modRes.second.end());
                appliedAnyModifier = true;
                break;
            }
        }
        if (!appliedAnyModifier) {
            ret.insert(ret.end(), stone);
        }
    }
    
    return ret;
}

std::vector<int64_t> nightruby::aoc::day11::applyModificationXTimes(
    const std::vector<int64_t>& stones,
    const std::vector<std::function<std::pair<bool, std::vector<int64_t>>(const int64_t&)>>& modificationRules,
    const int32_t& amount) {
    std::vector ret = stones;

    for (int i = 0; i < amount; ++i) {
        ret = modifyStones(ret, modificationRules);
    }

    return ret;
}

int64_t nightruby::aoc::day11::applyModificationXTimesThreaded(
    const std::vector<int64_t>& stones,
    const std::vector<std::function<std::pair<bool, std::vector<int64_t>>(const int64_t&)>>& modificationRules,
    const int32_t& amount) {
    int32_t headStart = 5;
    
    if (amount <= headStart) {
        return applyModificationXTimes(stones, modificationRules, amount).size();
    }

    auto futureStart = applyModificationXTimes(stones, modificationRules, headStart);
    
    struct ExecutionContext {
        int64_t startingStone;
        const std::vector<std::function<std::pair<bool, std::vector<int64_t>>(const int64_t&)>>& modificationRules;
        const int32_t& amount;
        
        std::vector<int64_t> exec() {
            return applyModificationXTimes({startingStone}, modificationRules, amount);
        }
    };
    
    const auto startingSize = futureStart.size();
    const auto remainingAmount = amount - headStart;
    std::vector<std::future<std::vector<int64_t>>> singleModification(startingSize);
    
    for (int i = 0; i < startingSize; ++i) {
        auto ctx = new ExecutionContext(futureStart[i], modificationRules, remainingAmount);
        singleModification[i] = std::async(std::launch::async, &ExecutionContext::exec, ctx);
    }

    int count = 0;
    for (int i = 0; i < startingSize; ++i) {
        auto modifiedStones = singleModification[i].get();
        count += modifiedStones.size();
    }

    return count;
}


//*****************************************************************************************************

struct Data {
    int64_t idx = -1;
    
    int64_t first = -1;
    int64_t second = -1;
};

struct EdgeTarget {
    int64_t a = -1;
    int64_t b = -1;
};

static constexpr auto countDigits = [](int64_t value) {
    int64_t digits = 1;
    for (int64_t num = 10; value >= num; num *= 10) {
        ++digits;
    }
    return digits;
};

static constexpr auto splitDigit = [](int64_t value, int64_t digits) {
    return std::div(value, powl(10, digits));
};

static void updateMapping(std::unordered_map<int64_t, Data>& mapping, int64_t value) {
    if (mapping.contains(value)) {
        return;
    }

    int64_t newIdx = mapping.size();
    if (value == 0) {
        mapping[value] = Data{ newIdx, 1, -1 };
        updateMapping(mapping, 1);
    } else if (int64_t const digits = countDigits(value); (digits & 1) == 0) {
        auto [q, r] = splitDigit(value, digits/2);
        mapping[value] = Data{newIdx, q, r};
        updateMapping(mapping, q);
        updateMapping(mapping, r);
    } else {
        auto x = value * 2024;
        mapping[value] = Data{newIdx, x, -1};
        updateMapping(mapping, x);
    }
}

int64_t nightruby::aoc::day11::applyModificationsMapped(
    const std::vector<int64_t>& stones,
    const int32_t& amount) {

    std::unordered_map<int64_t, Data> stoneGraph;

    for (auto stone : stones) {
        updateMapping(stoneGraph, stone);
    }

    int64_t nodeCount = stoneGraph.size();
    std::vector<EdgeTarget> edgeTargets(nodeCount);
    std::vector<int64_t> counts(nodeCount, 0);

    for (auto [_, data] : stoneGraph) {
        if (data.idx == -1) {
            continue;
        }

        edgeTargets[data.idx].a = stoneGraph[data.first].idx;
        if (data.second != -1) {
            edgeTargets[data.idx].b = stoneGraph[data.second].idx;
        }
    }

    for (auto stone : stones) {
        counts[stoneGraph[stone].idx]++;
    }

    std::vector<int64_t> nextCounts(nodeCount, 0);
    for (int i = 0; i < amount; ++i) {
        for (int cIdx = 0; cIdx < nodeCount; ++cIdx) {
            if (counts[cIdx] > 0) {
                auto target = edgeTargets[cIdx];
                nextCounts[target.a] += counts[cIdx];
                if (target.b != -1) {
                    nextCounts[target.b] += counts[cIdx];
                }
                
                counts[cIdx] = 0;
            }
        }
        
        std::swap(counts, nextCounts);
    }
    
    return sum(counts);
}
