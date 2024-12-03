#pragma once
#include <functional>

namespace nightruby::aoc {
    template<typename R, typename A, typename B>
    std::function<R(A)> partial(const std::function<R(A,B)>& func, const B& val) {
        return [func, val](A a) { return func(a, val); };
    }

    template<typename R, typename A, typename B, typename C>
    std::function<R(A, B)> partial(const std::function<R(A,B,C)>& func, const C& val) {
        return [func, val](A a, B b) { return func(a, b, val); };
    }

    template<typename R, typename A, typename B, typename C, typename D>
    std::function<R(A, B, C)> partial(const std::function<R(A,B,C,D)>& func, const D& val) {
        return [func, val](A a, B b, C c) { return func(a, b, c, val); };
    }
}
