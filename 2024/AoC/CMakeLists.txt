cmake_minimum_required (VERSION 3.8)

file(GLOB_RECURSE AOC_SRC src
    *.cpp
    *.hpp)

add_library (AoC STATIC
    ${AOC_SRC}
)

target_include_directories(AoC PRIVATE src)

# set to correct folder
set_property(TARGET AoC PROPERTY FOLDER "AoC") 