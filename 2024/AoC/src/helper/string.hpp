#pragma once
#include <list>
#include <regex>
#include <string>

namespace nightruby::aoc {
    inline std::list<std::string> split(const std::string& s, const std::string& regex) {
        std::list<std::string> substrs;

        const std::regex rgx(regex);

        std::sregex_token_iterator iter(
            s.begin(),
            s.end(),
            rgx,
            -1);

        const std::sregex_token_iterator end;

        for ( ; iter != end; ++iter) {
            substrs.push_back(*iter);
        }

        return substrs;
    }
}
