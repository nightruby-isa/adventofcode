#pragma once
#include <functional>
#include <set>

template<typename V>
bool none(std::set<V> set, std::function<bool(V)> validation) {
    for (auto el : set) {
        if (validation(el)) {
            return false;
        }
    }

    return true;
}
