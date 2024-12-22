#include "helper.hpp"

#include <unordered_map>
#include <unordered_set>

#include "helper/map.hpp"

nightruby::aoc::day22::State nightruby::aoc::day22::convertLine(const std::string& line, const State& state) {
    std::vector init(state.initialValues);

    init.push_back(std::stoll(line));
    
    return {.initialValues = init};
}

int64_t nightruby::aoc::day22::nextRand(int64_t curr) {
    constexpr int64_t pruneMod = 16777216;
    auto secret = curr;
    int64_t mod;
    
    mod = secret*64;
    secret = secret^mod;
    secret = secret%pruneMod;

    mod = secret/32;
    secret = secret^mod;
    secret = secret%pruneMod;

    mod = secret*2048;
    secret = secret^mod;
    secret = secret%pruneMod;

    return secret;
}

int64_t nightruby::aoc::day22::getRand(int64_t initial, int64_t position) {
    auto secret = initial;
    for (int i = 0; i < position; ++i) {
        secret = nextRand(secret);
    }
    return secret;
}

nightruby::aoc::day22::Sequence nightruby::aoc::day22::Sequence::moveNext() const {
    return { .a = b, .b = c, .c = d, .d = 0 };
}

bool nightruby::aoc::day22::Sequence::operator==(const Sequence& other) const {
    return a == other.a && b == other.b && c == other.c && d == other.d;
}

int64_t nightruby::aoc::day22::getMaxPrice(std::vector<int64_t> initialSecrets, int64_t size) {
    std::unordered_map<Sequence, int64_t> changeSequences;

    for (auto initialSecret : initialSecrets) {
        std::unordered_set<Sequence> checkedSequences;
        Sequence seq;

        auto prevPrice = initialSecret%10;

        auto secret = nextRand(initialSecret);
        auto currPrice = secret%10;
        seq.a = currPrice-prevPrice;

        prevPrice = currPrice;
        secret = nextRand(secret);
        currPrice = secret%10;
        seq.b = currPrice-prevPrice;


        prevPrice = currPrice;
        secret = nextRand(secret);
        currPrice = secret%10;
        seq.c = currPrice-prevPrice;

        for (int i = 3; i < size; ++i) {
            prevPrice = currPrice;
            secret = nextRand(secret);
            currPrice = secret%10;
            seq.d = currPrice-prevPrice;

            if (!checkedSequences.contains(seq)) {
                checkedSequences.insert(seq);
                auto profit = findOr(changeSequences, seq, static_cast<int64_t>(0));
                changeSequences.insert_or_assign(seq, profit+currPrice);
            }

            seq = seq.moveNext();
        }
    }

    int64_t max = 0;
    for (auto [seq, val] : changeSequences) {
        if (val > max) {
            max = val;
        }
    }
    return max;
}
