#include "helper.hpp"

nightruby::aoc::day04::State nightruby::aoc::day04::convertLine(const std::string& line, const State& state) {
    auto cs = state.chars;

    const std::vector row(line.begin(), line.end());
    cs.insert(cs.end(), row);

    return {.chars = cs};
}

std::vector<std::vector<int32_t>> nightruby::aoc::day04::searchCharacter(
    const std::vector<std::vector<char>>& chars,
    const char& charToSearch) {
    std::vector<std::vector<int32_t>> coords;

    for (int32_t rowIdx = 0; rowIdx < chars.size(); ++rowIdx) {
        auto row = chars[rowIdx];
        for (int32_t colIdx = 0; colIdx < row.size(); ++colIdx) {
            if (row[colIdx] == charToSearch) {
                coords.insert(coords.end(), {rowIdx, colIdx});
            }
        }
    }

    return coords;
}

bool nightruby::aoc::day04::matchesWord(
    const std::vector<int32_t>& startPoint,
    const std::string& word,
    const std::vector<int32_t>& direction,
    const std::vector<std::vector<char>>& chars) {
    const std::vector wordChars(word.begin(), word.end());
    auto maxX = chars.size();
    auto maxY = chars[0].size();

    for (int i = 0; i < wordChars.size(); ++i) {
        auto x = direction[0] * i + startPoint[0];
        auto y = direction[1] * i + startPoint[1];

        if (x < 0 || x >= maxX || y < 0 || y >= maxY || chars[x][y] != word[i]) {
            return false;
        }
    }

    return true;
}

bool nightruby::aoc::day04::matchesPattern(
    const std::vector<int32_t>& startPoint,
    const std::vector<std::vector<char>>& pattern,
    const std::vector<int32_t>& offset,
    const std::vector<std::vector<char>>& chars) {
    auto maxX = chars.size();
    auto maxY = chars[0].size();

    for (int pX = 0; pX < pattern.size(); ++pX) {
        for(int pY = 0; pY < pattern[pX].size(); ++pY) {
            auto pC = pattern[pX][pY];
            if (pC == 0) {
                continue;
            }
            
            auto x = pX + startPoint[0] + offset[0];
            auto y = pY + startPoint[1] + offset[1];

            if (x < 0 || x >= maxX || y < 0 || y >= maxY || chars[x][y] != pC) {
                return false;
            }
        }
    }

    return true;
}
