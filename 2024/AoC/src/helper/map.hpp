#pragma once
#include <functional>
#include <unordered_map>

namespace nightruby::aoc {
    template<typename K, typename V>
    V findOr(const std::unordered_map<K, V>& map, const K& key, const V& fallback) {
        auto it = map.find(key);
        return it != map.end() ? it->second : fallback;
    }

    template<typename K, typename V>
    V findOrLazy(const std::unordered_map<K, V>& map, const K& key, const std::function<V()>& fallbackFactory) {
        auto it = map.find(key);
        return it != map.end() ? it->second : fallbackFactory();
    }

    template<typename K, typename V>
    V findOrThrow(const std::unordered_map<K, V>& map, const K& key) {
        auto it = map.find(key);
        return it != map.end() ? it->second : throw std::exception("key not found");
    }
}
