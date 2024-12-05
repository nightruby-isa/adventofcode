#include "day05.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"
#include "helper/function.hpp"
#include "helper/string.hpp"
#include "helper/vector.hpp"

using namespace nightruby::aoc::day05;

void nightruby::aoc::runday05() {
    std::cout << "Day 05\n";

    const auto state = readInput<State>("inputs/day05.txt", State(), convertLine);

    const auto printJobs = map<std::vector<std::string>,std::vector<int32_t>>(
        state.printJobs,
        partial<std::vector<int32_t>, std::vector<std::string>, std::function<int32_t(std::string)>>(
            map<std::string, int32_t>,
            [](std::string p) { return std::stoi(p); }));
    const auto ruleSet = buildRuleSet(map<std::string, std::vector<int32_t>>(
        state.printRules,
        [](std::string s) {
            return map<std::string, std::int32_t>(
                splitVector(s, "\\|"),
                [](std::string p) { return std::stoi(p); });
        }));

    std::cout << "Challenge 1: " << sum(map<std::vector<int32_t>, int32_t>(printJobs, [&ruleSet](std::vector<int32_t> job) {
        if (isOrderValid(job, ruleSet)) {
            // rounding fuckery because 5/2 => 2.5 as an int 2
            const auto middleIndex = job.size()/2;
            return job[middleIndex];
        }
        return 0;
    }));

    std::cout << "\n";

    const auto dependencyGraph = buildDependencyGraph(ruleSet);
    
    std::cout << "Challenge 2: " << sum(map<std::vector<int32_t>, int32_t>(printJobs, [&ruleSet, &dependencyGraph](std::vector<int32_t> job) {
        if (isOrderValid(job, ruleSet)) {
            return 0;
        }

        const auto correctedJob = correctJob(std::set(job.begin(), job.end()), ruleSet, dependencyGraph);
        
        // rounding fuckery because 5/2 => 2.5 as an int 2
        const auto middleIndex = correctedJob.size()/2;
        return correctedJob[middleIndex];
    }));

    std::cout << "\n\n";
}
