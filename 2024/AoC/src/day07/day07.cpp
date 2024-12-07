#include "day07.hpp"

#include <iostream>

#include "helper.hpp"
#include "helper/file.hpp"
#include "helper/function.hpp"
#include "helper/vector.hpp"

using namespace nightruby::aoc::day07;

void nightruby::aoc::runday07() {
    std::cout << "Day 07\n";

    const auto state = readInput<State>("inputs/day07.txt", State(), convertLine);
    const auto intCalibrations = map<std::vector<std::string>, std::vector<int64_t>>(state.calibrations, mapToLong);

    const auto checkC1 = partial<int64_t, std::vector<int64_t>, std::vector<std::function<int64_t(const int64_t&, const int64_t&)>>>(checkCalibration, {add,mul});
    std::cout << "Challenge 1: " << sum(map<std::vector<int64_t>, int64_t>(intCalibrations, checkC1));

    std::cout << "\n";
    
    const auto checkC2 = partial<int64_t, std::vector<int64_t>, std::vector<std::function<int64_t(const int64_t&, const int64_t&)>>>(checkCalibration, {add,mul, concat});
    std::cout << "Challenge 2: " << sum(map<std::vector<int64_t>, int64_t>(intCalibrations, checkC2));

    std::cout << "\n\n";
}
