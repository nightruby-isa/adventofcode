#pragma once

#include <string>
#include <vector>

namespace nightruby::aoc::day22 {
    struct State {
        std::vector<int64_t> initialValues;
    };

    State convertLine(const std::string& line, const State& state);

    int64_t nextRand(int64_t curr);

    int64_t getRand(int64_t initial, int64_t position);

    struct Sequence {
        int64_t a;
        int64_t b;
        int64_t c;
        int64_t d;

        Sequence moveNext() const;

        bool operator==(const Sequence&) const;
    };
    
    int64_t getMaxPrice(std::vector<int64_t> initialSecrets, int64_t size);
}

template<>
struct std::hash<nightruby::aoc::day22::Sequence> {
    auto operator()(const nightruby::aoc::day22::Sequence &s) const -> size_t {
        return hash<string>()(std::to_string(s.a) + ":" + std::to_string(s.b) + ":" + std::to_string(s.c) + ":" + std::to_string(s.d));
    }
};
