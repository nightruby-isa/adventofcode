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

    template<typename R, typename V>
    R reduce(const std::vector<V>& list, const std::function<R(const R&, const V&)>& reduce, const R& init) {
        auto r = init;
        
        for (const auto value : list) {
            r = reduce(r, value);
        }

        return r;
    }

    inline int32_t sum(const std::vector<int32_t>& list) {
        return reduce<int32_t, int32_t>(list, [](int32_t a, int32_t b) { return a + b; }, 0);
    }
}