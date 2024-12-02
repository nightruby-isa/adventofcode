#pragma once
#include <functional>
#include <list>
#include <string>
#include <vector>

namespace nightruby::aoc::day02 {
    struct State {
        std::vector<std::list<int32_t>> reports;
    };

    struct EvaluationData {
        int32_t difference;
        bool firstIsAscending;
    };

    State convertLine(const std::string& line, const State& state);

    bool evaluateAscending(const EvaluationData& data);

    bool evaluateDifference(const EvaluationData& data);
    
    bool evaluateReport(const std::list<int32_t>& report, std::function<bool(EvaluationData data)> eval);
    
    int32_t countSaveReports(std::vector<bool> reportResults);
}
