#pragma once

#include <string>
#include <unordered_map>
#include <vector>

namespace nightruby::aoc::day21 {
    struct State {
        std::vector<std::string> doorCodes;
    };

    State convertLine(const std::string& line, const State& state);

    // <v is more efficient than v<   : dist <-A is longer than v-A
    // ^> is more efficient than >^   : after mult iterations ^-A is longer than >-A
    // <^ is more efficient than ^<   : dist <-A is longer than ^-A
    // v> is more efficient than >v   : dist v-> is longer than >-A
    const std::unordered_map<std::string, std::vector<std::string>> pathMapping = {
        // general moves on directional pad
        {"", {""}}, // A-A | ^-^ | <-< | v-v | >->
        {"^", {"<", ">"}}, // v-^ | >-A
        {"<", {"v<<", ">>^"}}, // A-^ | v-< | >-v
        {"v", {"<v", "^>"}}, // A-> | ^-v
        {">", {"v", "^"}}, // ^-A | <-v | v->
        {"<v", {"v<<", ">", "^>"}}, // A-v
        {"v<", {"<v", "<", ">>^"}}, // ^-<
        {"^>", {"<", "v>", "^"}}, // v-A
        {">^", {"v", "<^", ">"}}, // <-^
        {"v>", {"<v", ">", "^"}}, // ^->
        {"<^", {"v<<", ">^", ">"}}, // >-^
        {"<<", {"v<<", "", ">>^"}}, // >-<
        {">>", {"v", "", "^"}}, // <->
        {"v<<", {"<v", "<", "", ">>^"}}, // A-<
        {">>^", {"v", "", "<^", ">"}}, // <-A

        // special entries needed for number pad
        {"^<", {"<", "v<", ">>^"}},
        {">v", {"v", "<", "^>"}},
        {"^^", {"<", "", ">"}},
        {"vv", {"<v", "", "^>"}},
        {"^^^", {"<", "", "", ">"}},
        {"vvv", {"<v", "", "", "^>"}},
        {"<<v", {"v<<", "", ">", "^>"}},
        {"^>>", {"<", "v>", "", "^"}},
        {"<<^", {"v<<", "", ">^", ">"}},
        {"^<<", {"<", "v<", "", ">>^"}},
        {"v>>", {"<v", ">", "", "^"}},
        {">>v", {"v", "", "<", "^>"}},
        {"<vv", {"v<<", ">", "", "^>"}},
        {"^^>", {"<", "", "v>", "^"}},
        {"<^^", {"v<<", ">^", "", ">"}},
        {"^^<", {"<", "", "v<", ">>^"}},
        {"vv>", {"<v", "", ">", "^"}},
        {">vv", {"v", "<", "", "^>"}},
        {"<<^^", {"v<<", "", ">^", "", ">"}},
        {"^^<<", {"<", "", "v<", "", ">>^"}},
        {"vv>>", {"<v", "", ">", "", "^"}},
        {">>vv", {"v", "", "<", "", "^>"}},
        {"^^>>", {"<", "", "v>", "", "^"}},
        {"<<vv", {"v<<", "", ">", "", "^>"}},
        {"<^^^", {"v<<", ">^", "", "", ">"}},
        {"^^^<", {"<", "", "", "v<", ">>^"}},
        {"vvv>", {"<v", "", "", ">", "^"}},
        {">vvv", {"v", "<", "", "", "^>"}},
        {"^^^>", {"<", "", "", "v>", "^"}},
        {"<vvv", {"v<<", ">", "", "", "^>"}},
        {"^^^<<", {"<", "", "", "v<", "", ">>^"}},
        {">>vvv", {"v", "", "<", "", "", "^>"}},
    };

    const std::unordered_map<std::string, std::string> numberPathMapping = {
        {"AA", ""},
        {"00", ""},
        {"11", ""},
        {"22", ""},
        {"33", ""},
        {"44", ""},
        {"55", ""},
        {"66", ""},
        {"77", ""},
        {"88", ""},
        {"99", ""},

        {"A0", "<"},
        {"21", "<"},
        {"32", "<"},
        {"54", "<"},
        {"65", "<"},
        {"87", "<"},
        {"98", "<"},
        
        {"0A", ">"},
        {"12", ">"},
        {"23", ">"},
        {"45", ">"},
        {"56", ">"},
        {"78", ">"},
        {"89", ">"},

        {"20", "v"},
        {"3A", "v"},
        {"41", "v"},
        {"52", "v"},
        {"63", "v"},
        {"74", "v"},
        {"85", "v"},
        {"96", "v"},

        {"02", "^"},
        {"A3", "^"},
        {"14", "^"},
        {"25", "^"},
        {"36", "^"},
        {"47", "^"},
        {"58", "^"},
        {"69", "^"},

        {"84", "<v"},
        {"95", "<v"},
        {"51", "<v"},
        {"62", "<v"},
        {"30", "<v"},

        {"48", "^>"},
        {"59", "^>"},
        {"15", "^>"},
        {"26", "^>"},
        {"03", "^>"},

        {"57", "<^"},
        {"68", "<^"},
        {"24", "<^"},
        {"35", "<^"},
        {"A2", "<^"},
        {"01", "^<"}, // exception for same diagonal since <^ causes panic

        {"75", "v>"},
        {"86", "v>"},
        {"42", "v>"},
        {"53", "v>"},
        {"2A", "v>"},
        {"10", ">v"}, // exception for same diagonal since v> causes panic

        {"31", "<<"},
        {"64", "<<"},
        {"97", "<<"},

        {"13", ">>"},
        {"46", ">>"},
        {"79", ">>"},

        {"05", "^^"},
        {"A6", "^^"},
        {"17", "^^"},
        {"28", "^^"},
        {"39", "^^"},

        {"50", "vv"},
        {"6A", "vv"},
        {"71", "vv"},
        {"82", "vv"},
        {"93", "vv"},

        {"08", "^^^"},
        {"A9", "^^^"},

        {"80", "vvv"},
        {"9A", "vvv"},
        
        {"94", "<<v"},
        {"61", "<<v"},

        {"49", "^>>"},
        {"16", "^>>"},

        {"67", "<<^"},
        {"34", "<<^"},
        {"A1", "^<<"}, // exception for same diagonal since <<^ causes panic

        {"76", "v>>"},
        {"43", "v>>"},
        {"1A", ">>v"}, // exception for same diagonal since v>> causes panic

        {"81", "<vv"},
        {"92", "<vv"},
        {"60", "<vv"},
        
        {"18", "^^>"},
        {"29", "^^>"},
        {"06", "^^>"},

        {"27", "<^^"},
        {"38", "<^^"},
        {"A5", "<^^"},
        {"04", "^^<"}, // exception for same diagonal since <^^ causes panic

        {"72", "vv>"},
        {"83", "vv>"},
        {"5A", "vv>"},
        {"40", ">vv"}, // exception for same diagonal since vv> causes panic

        {"37", "<<^^"},
        {"A4", "^^<<"}, // exception for same diagonal since <<^^ causes panic

        {"73", "vv>>"},
        {"4A", ">>vv"}, // exception for same diagonal since vv>> causes panic

        {"19", "^^>>"},

        {"91", "<<vv"},

        {"A8", "<^^^"},
        {"07", "^^^<"}, // exception for same diagonal since <^^^ causes panic

        {"8A", "vvv>"},
        {"70", ">vvv"}, // exception for same diagonal since vvv> causes panic
        
        {"09", "^^^>"},

        {"90", "<vvv"},

        {"A7", "^^^<<"}, // exception for same diagonal since ^^^<< causes panic

        {"7A", ">>vvv"}, // exception for same diagonal since >>vvv causes panic
    };
    
    // const std::unordered_map<KeyChange, std::string> keyChangeMap = {
    //     // {KeyChange('A', 'A'), "A"},
    //     // {KeyChange('A', '^'), "<A"},
    //     // {KeyChange('A', '<'), "v<<A"},
    //     // {KeyChange('A', 'v'), "<vA"}, //more efficient later than v<A
    //     // {KeyChange('A', '>'), "vA"},
    //
    //     // {KeyChange('^', 'A'), ">A"},
    //     // {KeyChange('^', '^'), "A"},
    //     // {KeyChange('^', '<'), "v<A"},
    //     // {KeyChange('^', 'v'), "vA"},
    //     // {KeyChange('^', '>'), "v>A"},
    //
    //     // {KeyChange('<', 'A'), ">>^A"},
    //     // {KeyChange('<', '^'), ">^A"},
    //     // {KeyChange('<', '<'), "A"},
    //     // {KeyChange('<', 'v'), ">A"},
    //     // {KeyChange('<', '>'), ">>A"},
    //
    //     // {KeyChange('v', 'A'), ">^A"}, //more efficient later than ^>A
    //     // {KeyChange('v', '^'), "^A"},
    //     // {KeyChange('v', '<'), "<A"},
    //     // {KeyChange('v', 'v'), "A"},
    //     // {KeyChange('v', '>'), ">A"},
    //
    //     // {KeyChange('>', 'A'), "^A"},
    //     // {KeyChange('>', '^'), "<^A"}, //more efficient later than ^<A
    //     // {KeyChange('>', '<'), "<<A"},
    //     // {KeyChange('>', 'v'), "<A"},
    //     // {KeyChange('>', '>'), "A"},
    // };
    
    // std::string pressNumberPad(std::string outputKeySequence);
    //
    // std::string pressDirectionalPad(std::string outputKeySequence);

    int64_t calcTotalComplexities(std::vector<std::string> doorCodes, int64_t numberOfDirectionalPads);
}