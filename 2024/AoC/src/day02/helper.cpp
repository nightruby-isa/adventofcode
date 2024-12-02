#include "helper.hpp"

#include <valarray>

#include "helper/list.hpp"
#include "helper/string.hpp"

nightruby::aoc::day02::State nightruby::aoc::day02::convertLine(const std::string& line, const State& state) {
    auto parts = split(line, "\\s+");
    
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

bool nightruby::aoc::day02::evaluateReport(const std::list<int32_t>& report, std::function<bool(EvaluationData data)> eval) {
    auto it = report.begin();
    auto previousVal = *it;
    ++it;

    const bool isAscending = previousVal - *it < 0;
    
    for (; it != report.end(); ++it) {
        const auto diff = previousVal - *it;

        if (!eval({ diff, isAscending } )) {
            return false;
        }

        previousVal = *it;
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
