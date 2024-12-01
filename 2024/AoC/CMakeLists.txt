cmake_minimum_required (VERSION 3.8)

file(GLOB_RECURSE AOC_SRC src
    *.cpp
    *.hpp)

add_executable (AdventOfCode
    ${AOC_SRC}
)

target_include_directories(AdventOfCode PRIVATE src)

# set to correct folder
set_property(TARGET AdventOfCode PROPERTY FOLDER "AdventOfCode")