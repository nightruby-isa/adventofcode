#pragma once
#include <functional>

namespace nightruby::aoc {
    template<typename A>
    std::function<bool(A)> _and(const std::function<bool(A)>& aFunc, const std::function<bool(A)>& bFunc) {
        return [&aFunc, &bFunc](A a) { return aFunc(a) && bFunc(a); };
    }
}
