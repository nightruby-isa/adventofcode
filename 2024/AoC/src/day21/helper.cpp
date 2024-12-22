#include "helper.hpp"

#include "helper/map.hpp"
#include "helper/math.hpp"
#include "helper/string.hpp"

nightruby::aoc::day21::State nightruby::aoc::day21::convertLine(const std::string& line, const State& state) {
    std::vector codes(state.doorCodes);
    codes.push_back(line);
    return {.doorCodes = codes};
}

// std::string nightruby::aoc::day21::pressNumberPad(std::string outputKeySequence) {
//     std::string input;
//
//     Vector pos(2,3);
//     for (auto key : outputKeySequence) {
//         Vector keyPos;
//         switch (key) {
//             case '7':
//                 keyPos = {0,0};
//                 break;
//             case '8':
//                 keyPos = {1,0};
//                 break;
//             case '9':
//                 keyPos = {2,0};
//                 break;
//             case '4':
//                 keyPos = {0,1};
//                 break;
//             case '5':
//                 keyPos = {1,1};
//                 break;
//             case '6':
//                 keyPos = {2,1};
//                 break;
//             case '1':
//                 keyPos = {0,2};
//                 break;
//             case '2':
//                 keyPos = {1,2};
//                 break;
//             case '3':
//                 keyPos = {2,2};
//             break;
//             case '0':
//                 keyPos = {1,3};
//             break;
//             case 'A':
//                 keyPos = {2,3};
//             break;
//             default: throw std::exception("unknown key");
//         }
//
//         if (pos.y == 3) {
//             for (int64_t i = pos.y; i > keyPos.y; i--) {
//                 input += "^";
//             }
//             if (pos.x > keyPos.x) {
//                 for (int64_t i = pos.x; i > keyPos.x; i--) {
//                     input += "<";
//                 }
//             } else {
//                 for (int64_t i = pos.x; i < keyPos.x; i++) {
//                     input += ">";
//                 }
//             }
//         } else {
//             if (pos.x > keyPos.x) {
//                 for (int64_t i = pos.x; i > keyPos.x; i--) {
//                     input += "<";
//                 }
//             } else {
//                 for (int64_t i = pos.x; i < keyPos.x; i++) {
//                     input += ">";
//                 }
//             }
//
//             if (pos.y > keyPos.y) {
//                 for (int64_t i = pos.y; i > keyPos.y; i--) {
//                     input += "^";
//                 }
//             } else {
//                 for (int64_t i = pos.y; i < keyPos.y; i++) {
//                     input += "v";
//                 }
//             }
//         }
//         input+="A";
//         pos = keyPos;
//     }
//
//     return input;
// }
// std::string nightruby::aoc::day21::pressDirectionalPad(std::string outputKeySequence) {
//     std::string input;
//
//     Vector pos(2,0);
//     for (auto key : outputKeySequence) {
//         Vector keyPos;
//         switch (key) {
//             case '^':
//                 keyPos = {1,0};
//                 break;
//             case 'A':
//                 keyPos = {2,0};
//                 break;
//             case '<':
//                 keyPos = {0,1};
//                 break;
//             case 'v':
//                 keyPos = {1,1};
//                 break;
//             case '>':
//                 keyPos = {2,1};
//                 break;
//             default: throw std::exception("unknown key");
//         }
//
//         if (pos.y == 0) {
//             if (keyPos.y == 1) {
//                 input += "v";
//             }
//             if (pos.x > keyPos.x) {
//                 for (int64_t i = pos.x; i > keyPos.x; i--) {
//                     input += "<";
//                 }
//             } else {
//                 for (int64_t i = pos.x; i < keyPos.x; i++) {
//                     input += ">";
//                 }
//             }
//         } else {
//             if (pos.x > keyPos.x) {
//                 for (int64_t i = pos.x; i > keyPos.x; i--) {
//                     input += "<";
//                 }
//             } else {
//                 for (int64_t i = pos.x; i < keyPos.x; i++) {
//                     input += ">";
//                 }
//             }
//
//             if (keyPos.y == 0) {
//                 input += "^";
//             }
//         }
//         input+="A";
//         pos = keyPos;
//     }
//
//     return input;
// }

int64_t nightruby::aoc::day21::calcTotalComplexities(std::vector<std::string> doorCodes, int64_t numberOfDirectionalPads) {
    int64_t total = 0;

    for (auto doorCode : doorCodes) {
        std::unordered_map<std::string, int64_t> sequencesWithOccurrence;

        {
            std::string key{'A', doorCode[0]};
            const auto& seq = numberPathMapping.at(key);
            sequencesWithOccurrence.insert_or_assign(seq, 1);
        }

        for (int i = 0; i < doorCode.length()-1; ++i) {
            std::string key = doorCode.substr(i, 2);
            const auto& seq = numberPathMapping.at(key);
            auto occ = findOr(sequencesWithOccurrence, seq, static_cast<int64_t>(0));
            sequencesWithOccurrence.insert_or_assign(seq, occ+1);
        }

        for (int i = 0; i < numberOfDirectionalPads; ++i) {
            std::unordered_map<std::string, int64_t> nextSequences;

            for (auto [seq, occ] : sequencesWithOccurrence) {
                const auto& followUps = pathMapping.at(seq);

                for (auto followUp : followUps) {
                    auto currCount = findOr(nextSequences, followUp, static_cast<int64_t>(0));
                    nextSequences.insert_or_assign(followUp, currCount + occ);
                }
            }

            sequencesWithOccurrence = nextSequences;
        }
        
        int64_t inputLength = 0;
        for (auto [sequence, occurrence] : sequencesWithOccurrence) {
            inputLength += occurrence * (sequence.length()+1); // plus 1 for A press
        }
        auto number = std::stoll(getMatchedGroups(doorCode, "([0-9]+)A")[0]);
        total += number*inputLength;
    }
    
    return total;
}


