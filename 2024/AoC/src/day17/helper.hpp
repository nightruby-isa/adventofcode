#pragma once

#include <string>
#include <vector>

namespace nightruby::aoc::day17 {
    struct State {
        int A;
        int B;
        int C;
        std::vector<int> program;
    };

    State convertLine(const std::string& line, const State& state);

    enum OptCodes {
        ADV = 0,
        BXL = 1,
        BST = 2,
        JNZ = 3,
        BXC = 4,
        OUT = 5,
        BDV = 6,
        CDV = 7
    };

    constexpr unsigned int NUMBER = 0b111;
    
    struct Computer {
        // registers;
        unsigned int A = 0;
        unsigned int B = 0;
        unsigned int C = 0;

        // instruction pointer;
        int ip = 0;

        std::vector<int> RunProgram(std::vector<int> program);
        
        unsigned int GetComboOperand(int op);
    };

    unsigned int findLowestAForCopy(std::vector<int> program);
}
