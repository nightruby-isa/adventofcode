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

    const auto c1SingleEvaluation = _and<EvaluationData>(evaluateAscending, evaluateDifference);
    const auto c1Evaluation = partial<bool, std::list<int32_t>, std::function<bool(EvaluationData)>>(evaluateReport, c1SingleEvaluation);
    std::cout << "Challenge 1: Number of save reports is " << countSaveReports(map<std::list<int32_t>, bool>(state.reports, c1Evaluation));

    std::cout << "\n";
}
