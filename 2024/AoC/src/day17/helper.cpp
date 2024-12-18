#include "helper.hpp"

#include <future>

#include "helper/string.hpp"

nightruby::aoc::day17::State nightruby::aoc::day17::convertLine(const std::string& line, const State& state) {
    if (line.empty()) {
        return state;
    }

    int a = state.A;
    int b = state.B;
    int c = state.C;
    
    auto g = getMatchedGroups(line, "Register A: ([0-9]+)");
    if (!g.empty()) {
        a = std::stoi(g[0]);
    }
    g = getMatchedGroups(line, "Register B: ([0-9]+)");
    if (!g.empty()) {
        b = std::stoi(g[0]);
    }
    g = getMatchedGroups(line, "Register C: ([0-9]+)");
    if (!g.empty()) {
        c = std::stoi(g[0]);
    }

    std::vector prog(state.program);
    g = getMatchedGroups(line, "Program: ([0-9,]+)");
    if (!g.empty()) {
        auto str = g[0];

        for (int i = 0; i < str.length(); i+=2) {
            prog.push_back(str[i] - '0');
        }
    }
    
    return {a,b,c,prog};
}

std::vector<int> nightruby::aoc::day17::Computer::RunProgram(std::vector<int> program) {
    std::vector<int> _stdout;
    
    while (ip < program.size()) {
        const auto op = ip+1;
        switch (static_cast<OptCodes>(program[ip])) {
            case ADV:
                A = A / static_cast<unsigned int>(powl(2, GetComboOperand(program[op])));
                break;
            case BXL:
                B = B ^ static_cast<unsigned int>(program[op]);
                break;
            case BST:
                B = GetComboOperand(program[op]) & NUMBER; // quick mod 8
                break;
            case JNZ:
                if (A != 0) {
                    ip = program[op];
                    continue;
                }
                break;
            case BXC:
                B = B^C;
                break;
            case OUT:
                _stdout.push_back(GetComboOperand(program[op]) & NUMBER);
                break;
            case BDV:
                B = A / static_cast<unsigned int>(powl(2, GetComboOperand(program[op])));
                break;
            case CDV:
                C = A / static_cast<unsigned int>(powl(2, GetComboOperand(program[op])));
                break;
        }

        ip += 2;
    }

    return _stdout;
}

unsigned int nightruby::aoc::day17::Computer::GetComboOperand(int op) {
    switch (op) {
        case 0:
        case 1:
        case 2:
        case 3:
            return static_cast<unsigned int>(op);
        case 4:
            return A;
        case 5:
            return B;
        case 6:
            return C;
        case 7:
            throw std::exception("invalid operand");
        default:
            throw std::exception("kernel panic (╯°□°)╯︵ ┻━┻");
    }
}

unsigned int nightruby::aoc::day17::findLowestAForCopy(std::vector<int> program) {
    unsigned int a = 0;
    while(true) {
        Computer c = {.A = a};
        const std::vector<int> out = c.RunProgram(program);
        if (out == program) {
            return a;
        }
        
        a++;
    }
}