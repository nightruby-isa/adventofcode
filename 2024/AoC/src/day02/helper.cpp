#include "helper.hpp"

#include "helper/list.hpp"
#include "helper/string.hpp"

nightruby::aoc::day02::State nightruby::aoc::day02::convertLine(const std::string& line, const State& state) {
    auto parts = split(line, "\\s+");
    
    auto reports(state.reports);

    const auto stoiDefault = [](const std::string& a) { return std::stoi(a); };
    
    reports.push_back(map<std::string, uint32_t>(parts, stoiDefault));
    
    return { .reports = reports };
}