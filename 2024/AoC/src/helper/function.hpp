#pragma once
#include <functional>

namespace nightruby::aoc {
    template<typename R, typename A, typename B>
    std::function<R(A)> partial(const std::function<R(A,B)>& func, const B& valB) {
        return [&func, &valB](A a) { return func(a, valB); };
    }
}
