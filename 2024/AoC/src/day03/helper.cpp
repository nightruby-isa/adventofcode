#include "helper.hpp"

#include "helper/string.hpp"

nightruby::aoc::day03::State nightruby::aoc::day03::convertLine(const std::string& line, const State& state) {
    auto muls(state.muls);

    auto m = matches(line, "mul\\([0-9]+,[0-9]+\\)");
    
    muls.insert(muls.end(), m.begin(), m.end());
    
    return {
        .muls = muls
    };
}
