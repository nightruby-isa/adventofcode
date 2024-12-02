#pragma once
#include <functional>
#include <vector>

namespace nightruby::aoc {
    template<typename A, typename B>
    std::vector<B> map(const std::vector<A>& list, const std::function<B(const A&)>& map) {
        std::vector<B> result;

        for (const auto& el : list) {
            result.push_back(map(el));
        }
        
        return result;
    }
}