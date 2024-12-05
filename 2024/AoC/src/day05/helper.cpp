#include "helper.hpp"

#include "helper/string.hpp"

nightruby::aoc::day05::State nightruby::aoc::day05::convertLine(const std::string& line, const State& state) {
    auto rules = state.printRules;
    auto jobs = state.printJobs;
    
    if (matches(line, "[0-9]+\\|[0-9]+")) {
        rules = std::unordered_map(state.printRules);
        const auto ruleValues = splitVector(line, "\\|");
        rules.insert_or_assign(ruleValues[0], ruleValues[1]);
    } else if (matches(line, "([0-9]+,)*[0-9]+")) {
        jobs = std::vector(state.printJobs);
        const auto job = splitVector(line, ",");
        jobs.insert(jobs.end(), job);
    }
    
    return { .printRules = rules, .printJobs = jobs };
}
