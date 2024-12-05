#include "helper.hpp"

#include <valarray>

#include "helper/function.hpp"
#include "helper/list.hpp"
#include "helper/string.hpp"

nightruby::aoc::day02::State nightruby::aoc::day02::convertLine(const std::string& line, const State& state) {
    auto parts = splitList(line, "\\s+");
    
    auto reports(state.reports);

    const auto stoiDefault = [](const std::string& a) { return std::stoi(a); };
    
    reports.push_back(map<std::string, int32_t>(parts, stoiDefault));
    
    return { .reports = reports };
}

bool nightruby::aoc::day02::evaluateAscending(const EvaluationData& data) {
    return (data.difference < 0 && data.firstIsAscending) || (data.difference > 0 && !data.firstIsAscending);
}

bool nightruby::aoc::day02::evaluateDifference(const EvaluationData& data) {
    auto abs = std::abs(data.difference);
    return abs >= 1 && abs <= 3;
}

bool nightruby::aoc::day02::instantFailEvaluation(const std::list<int32_t>& report, const std::function<bool(EvaluationData data)>& eval) {
    return evaluateReport(report, eval, -1, [](const int32_t&, const int32_t&) { return false; });
}

bool nightruby::aoc::day02::singleRerunEvaluation(const std::list<int32_t>& report, const std::function<bool(EvaluationData data)>& eval) {
    auto instantFailEvaluation = partial<bool, std::list<int32_t>, std::function<bool(EvaluationData)>, int32_t, std::function<bool(int32_t, int32_t)>>(
        evaluateReport,
        [](const int32_t&, const int32_t&) { return false; });
    
    return evaluateReport(
        report,
        eval,
        -1,
        [report, eval, &instantFailEvaluation](const int32_t& first, const int32_t& second) {
            // if the first index is 1 it might be that skipping the start solves the problem
            if (first == 1 && instantFailEvaluation(report, eval, 0)) {
                return true;
            }
            return instantFailEvaluation(report, eval, first) || instantFailEvaluation(report, eval, second);
        });
}

bool nightruby::aoc::day02::evaluateReport(
    const std::list<int32_t>& report,
    std::function<bool(EvaluationData data)> eval,
    const int32_t& skipIndex,
    std::function<bool(const int32_t&, const int32_t&)> reevaluation) {
    auto it = report.begin();
    auto index = 0;

    if (index == skipIndex) {
        ++it;
        index++;
    }
    
    auto previousVal = *it;
    auto previousIndex = index;
    ++it;
    index++;

    bool firstIt = true;
    bool isAscending = previousVal - *it < 0;

    for (; it != report.end(); ++it, index++) {
        if (index == skipIndex) {
            ++it;
            index++;
            if (firstIt) {
                isAscending = previousVal - *it < 0;
            }
        }
        if (it == report.end()) {
            break;
        }
        
        const auto diff = previousVal - *it;
        
        if (!eval({ diff, isAscending } )) {
            return reevaluation(previousIndex, index);
        }

        previousIndex = index;
        previousVal = *it;
        firstIt = false;
    }

    return true;
}

int32_t nightruby::aoc::day02::countSaveReports(std::vector<bool> reportResults) {
    int32_t count = 0;

    for (auto result : reportResults) {
        if (result) {
            count++;
        }
    }

    return count;
}
