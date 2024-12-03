#include "day02.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"
#include "helper/function.hpp"
#include "helper/logic.hpp"
#include "helper/vector.hpp"

using namespace nightruby::aoc::day02;

void nightruby::aoc::runday02() {
    std::cout << "Day 02\n";

    const auto state = readInput<State>("inputs/day02.txt", State(), convertLine);

    const auto singleEvaluation = _and<EvaluationData>(evaluateAscending, evaluateDifference);
    const auto instantEvaluation = partial<bool, std::list<int32_t>, std::function<bool(EvaluationData)>>(instantFailEvaluation, singleEvaluation);
    std::cout << "Challenge 1: Number of save reports is " << countSaveReports(map<std::list<int32_t>, bool>(state.reports, instantEvaluation));

    std::cout << "\n";
    
    const auto dampenedEvaluation = partial<bool, std::list<int32_t>, std::function<bool(EvaluationData)>>(singleRerunEvaluation, singleEvaluation);
    std::cout << "Challenge 2: Number of save reports is " << countSaveReports(map<std::list<int32_t>, bool>(state.reports, dampenedEvaluation));

    std::cout << "\n\n";
}
