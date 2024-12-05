#pragma once

#include <set>
#include <string>
#include <unordered_map>
#include <unordered_map>

namespace nightruby::aoc::day05 {
    struct State {
        std::vector<std::string> printRules;
        std::vector<std::vector<std::string>> printJobs;
    };

    State convertLine(const std::string& line, const State& state);

    std::unordered_map<int32_t, std::set<int32_t>> buildRuleSet(std::vector<std::vector<int32_t>> rules);
    
    bool isOrderValid(std::vector<int32_t> printJob, std::unordered_map<int32_t, std::set<int32_t>> rules);

    std::unordered_map<int32_t, std::set<int32_t>> buildDependencyGraph(std::unordered_map<int32_t, std::set<int32_t>> rules);
    
    std::vector<int32_t> correctJob(std::set<int32_t> printJob, std::unordered_map<int32_t, std::set<int32_t>> rules, std::unordered_map<int32_t, std::set<int32_t>> dependencyGraph);
}
