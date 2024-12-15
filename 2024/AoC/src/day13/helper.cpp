#include "helper.hpp"

#include "helper/string.hpp"

nightruby::aoc::day13::Vector nightruby::aoc::day13::Vector::invert() {
    return {-x, -y};
}

nightruby::aoc::day13::Vector nightruby::aoc::day13::Vector::operator+(Vector v) {
    return {x+v.x, y+v.y};
}

nightruby::aoc::day13::State nightruby::aoc::day13::convertLine(const std::string& line, const State& state) {
    if (line.empty()) {
        return state;
    }

    std::vector temp(state.tempLines);
    temp.push_back(line);
    
    if (temp.size() != 3) {
        return { .machines = state.machines, .tempLines = temp };
    }

    std::vector machines(state.machines);

    auto aData = getMatchedGroups(temp[0], "Button A: X\\+([0-9]+), Y\\+([0-9]+)");
    auto bData = getMatchedGroups(temp[1], "Button B: X\\+([0-9]+), Y\\+([0-9]+)");
    auto prizeData = getMatchedGroups(temp[2], "Prize: X=([0-9]+), Y=([0-9]+)");

    machines.push_back({
        .a = {std::stol(aData[0]), std::stol(aData[1])},
        .b = {std::stol(bData[0]), std::stol(bData[1])},
        .prize = {std::stol(prizeData[0]), std::stol(prizeData[1])},
    });
    
    return { .machines = machines, .tempLines = std::vector<std::string>()};
}

std::pair<int64_t, int64_t> nightruby::aoc::day13::findScalars(Machine machine) {
    // 0/0 + s*ax/ay = px/py + t*bx/by
    // 0 + s*ax = px + t*bx => s*ax = px + t*bx => s = (px + t*bx) / ax
    // 0 + s*ay = py + t*by => (px + t*bx) / ax * ay = py + t*by => px*ay + t*bx*ay = py*ax + t*by*ax
    // => t*bx*ay - t*by*ax = py*ax - px*ay => t* (bx*ay - by*ax) = py*ax - px*ay => t = (py*ax - px*ay)/(bx*ay - by*ax)

    // use invert of b to point towards each other
    auto b = machine.b.invert();
    
    auto [tq, tr] = div(
        machine.prize.y * machine.a.x - machine.prize.x * machine.a.y,
        b.x*machine.a.y - b.y*machine.a.x);

    if (tr != 0) {
        return {-1, -1};
    }

    auto [sq, sr] = div(
        machine.prize.x + tq*b.x,
        machine.a.x);

    if (sr != 0) {
        return {-1, -1};
    }

    return {sq, tq};
}

int64_t nightruby::aoc::day13::calcOptimizedTokenPrice(std::vector<Machine> machines, Vector prizeOffset) {
    int64_t tokenPrice = 0;

    for (auto machine : machines) {
        auto [aPress, bPress] = findScalars({machine.a, machine.b, machine.prize+prizeOffset});
        if (aPress >= 0 && bPress >= 0) {
            tokenPrice += (aPress*3 + bPress);
        }
    }
    
    return tokenPrice;
}
