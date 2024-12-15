#pragma once
#include <list>
#include <regex>
#include <string>

namespace nightruby::aoc {
    inline std::list<std::string> splitList(const std::string& s, const std::string& regex) {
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

    inline std::vector<std::string> splitVector(const std::string& s, const std::string& regex) {
        std::vector<std::string> substrs;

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

    inline int64_t firstMatch(const std::string& s, const std::string& regex) {
        std::vector<std::string> groups;
        
        const std::regex rgx(regex);
        std::smatch match;

        return std::regex_search(s, match, rgx) ? match.position(0) : -1;
    }
    
    inline bool matches(const std::string& s, const std::string& regex) {
        std::vector<std::string> groups;
        
        const std::regex rgx(regex);
        std::smatch match;

        // idx 0 => whole match
        return std::regex_search(s, match, rgx)
            && match.str(0) == s;
    }

    inline std::vector<std::string> getMatches(const std::string& s, const std::string& regex) {
        std::vector<std::string> matches;
        
        const std::regex rgx(regex);

        std::sregex_iterator iter(s.begin(), s.end(), rgx);
        const std::sregex_iterator end;

        for ( ; iter != end; ++iter) {
            matches.push_back(iter->str());
        }

        return matches;
    }

    inline std::vector<std::string> getMatchedGroups(const std::string& s, const std::string& regex) {
        std::vector<std::string> groups;
        
        const std::regex rgx(regex);
        std::smatch match;
        
        if (std::regex_search(s, match, rgx)) {
            // idx 0 => whole match, which is irrelevant
            for (int i = 1; i < match.size(); ++i) {
                groups.push_back(match.str(i));
            }
        }

        return groups;
    }
}
