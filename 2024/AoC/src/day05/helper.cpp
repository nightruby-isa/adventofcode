#include "helper.hpp"

#include <set>
#include <stack>

#include "helper/map.hpp"
#include "helper/set.hpp"
#include "helper/string.hpp"

nightruby::aoc::day05::State nightruby::aoc::day05::convertLine(const std::string& line, const State& state) {
    auto rules = state.printRules;
    auto jobs = state.printJobs;
    
    if (matches(line, "[0-9]+\\|[0-9]+")) {
        rules.insert(rules.end(), line);
    } else if (matches(line, "([0-9]+,)*[0-9]+")) {
        jobs = std::vector(state.printJobs);
        const auto job = splitVector(line, ",");
        jobs.insert(jobs.end(), job);
    }
    
    return { .printRules = rules, .printJobs = jobs };
}

std::unordered_map<int32_t, std::set<int32_t>> nightruby::aoc::day05::buildRuleSet(std::vector<std::vector<int32_t>> rules) {
    std::unordered_map<int32_t, std::set<int32_t>> ruleSet;
    
    for (auto rule : rules) {
        auto pagesAfter = findOr(ruleSet, rule[0], std::set<int32_t>());

        pagesAfter.insert(rule[1]);
        
        ruleSet.insert_or_assign(rule[0], pagesAfter);
    }

    return ruleSet;
}

bool nightruby::aoc::day05::isOrderValid(std::vector<int32_t> printJob, std::unordered_map<int32_t, std::set<int32_t>> rules) {
    std::set<int32_t> printedPages;
    
    for (auto page : printJob) {
        auto pagesToPrintAfter = findOr(rules, page, std::set<int32_t>());

        for (auto pageToPrintAfter : pagesToPrintAfter) {
            if (printedPages.contains(pageToPrintAfter)) {
                return false;
            }
        }

        printedPages.insert(page);
    }
    return true;
}

std::unordered_map<int32_t, std::set<int32_t>> nightruby::aoc::day05::buildDependencyGraph(
    std::unordered_map<int32_t, std::set<int32_t>> rules) {
    std::unordered_map<int32_t, std::set<int32_t>> dependencyGraph;

    for (const auto& rule : rules) {
        for (auto laters = rule.second; auto later : laters) {
            auto dependsUpon = findOr(dependencyGraph, later, std::set<int32_t>());
            dependsUpon.insert(dependsUpon.end(), rule.first);
            dependencyGraph.insert_or_assign(later, dependsUpon);
        }
    }

    return dependencyGraph;
}

std::vector<int32_t> correctWithStart(
    int32_t startPage,
    std::set<int32_t> printJob,
    std::unordered_map<int32_t, std::set<int32_t>> rules,
    std::unordered_map<int32_t, std::set<int32_t>> dependencyGraph) {
    const std::set<int32_t> empty;
    
    std::stack<int32_t> workStack;
    std::vector<int32_t> job;
    std::set<int32_t> added;

    job.insert(job.end(), startPage);
    added.insert(startPage);

    auto followUps = nightruby::aoc::findOr(rules, startPage, empty);
    for (auto followUp : followUps) {
        if (printJob.contains(followUp)) {
            if (added.contains(followUp)) {
                return job;
            }
            workStack.push(followUp);
        }
    }

    while (!workStack.empty()) {
        auto next = workStack.top();
        workStack.pop();

        if (added.contains(next)) {
            continue;
        }
        
        bool isAllowedNow = true;
        auto depends = nightruby::aoc::findOr(dependencyGraph, next, empty);
        for (auto el : depends) {
            if (printJob.contains(el) && !added.contains(el)) {
                isAllowedNow = false;
                break;
            }
        }

        if (isAllowedNow) {
            job.insert(job.end(), next);
            added.insert(next);
            followUps = nightruby::aoc::findOr(rules, next, empty);
            for (auto followUp : followUps) {
                if (printJob.contains(followUp)) {
                    if (added.contains(followUp)) {
                        return job;
                    }
                    workStack.push(followUp);
                }
            }
        }
    }

    return job;
}

std::vector<int32_t> nightruby::aoc::day05::correctJob(
    std::set<int32_t> printJob,
    std::unordered_map<int32_t, std::set<int32_t>> rules,
    std::unordered_map<int32_t, std::set<int32_t>> dependencyGraph) {
    for (auto startPage: printJob) {
        auto possibleSolution = correctWithStart(startPage, printJob, rules, dependencyGraph);
        if (possibleSolution.size() == printJob.size()) {
            return possibleSolution;
        }
    }

    throw std::exception("No Solution found");
}


