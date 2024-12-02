#pragma once
#include <functional>
#include <string>
#include <fstream>

#include <filesystem>
#include <iostream>
namespace fs = std::filesystem;

namespace nightruby::aoc {
    template<typename T>
    T readInput(
        const std::string& fileName,
        const T& initState,
        std::function<T(const std::string& line, const T& state)> lineConversion) {

        fs::path p = fileName;
        std::cout << absolute(p);
        
        std::ifstream file;
        file.open(fileName);

        if (!file.is_open()) {
            throw std::invalid_argument("File could not be loaded: " + fileName);
        }

        std::string line;

        auto state = initState;
    
        while(getline(file, line)) {
            state = lineConversion(line, state);
        }

        file.close();

        return state;
    }
}
