#pragma once
#include <functional>
#include <list>

namespace nightruby::aoc {
    template<typename A, typename B>
    std::list<B> map(const std::list<A>& list, const std::function<B(const A&)>& map) {
        std::list<B> result;

        for (auto el : list) {
            result.push_back(map(el));
        }
        
        return result;
    }
}