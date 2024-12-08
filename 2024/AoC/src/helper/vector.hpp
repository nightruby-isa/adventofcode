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

    inline std::vector<int64_t> mapToLong(const std::vector<std::string>& list) {
        std::vector<int64_t> result;
        result.reserve(list.size());

        for (auto el : list) {
            result.push_back(std::stoll(el));
        }
        
        return result;
    }

    template<typename V>
    std::vector<V> flatten(const std::vector<std::vector<V>>& list) {
        std::vector<V> r;
        
        for (const auto value : list) {
            r.insert(r.end(), value.begin(), value.end());
        }

        return r;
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

    inline int64_t sum(const std::vector<int64_t>& list) {
        return reduce<int64_t, int64_t>(list, [](int64_t a, int64_t b) { return a + b; }, 0);
    }

    inline int32_t sum(const std::vector<bool>& list) {
        return reduce<int32_t, bool>(list, [](int32_t a, bool b) { return b ? a + 1 : a; }, 0);
    }

    inline std::vector<int32_t> invert(const std::vector<int32_t>& list) {
        return map<int32_t, int32_t>(list, [](int32_t v) { return -v; });
    }
}