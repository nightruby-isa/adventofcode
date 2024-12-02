#pragma once
#include <unordered_map>

namespace nightruby::aoc {
    template<typename K, typename V>
    V findOr(const std::unordered_map<K, V>& map, const K& key, const V& fallback) {
        auto it = map.find(key);
        return it != map.end() ? it->second : fallback;
    }
}
