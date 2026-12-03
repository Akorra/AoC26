cmake_minimum_required(VERSION 3.25)

project(aoc26
        DESCRIPTION "Advent of Code 2026"
        LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)   # -std=c++23, not -std=gnu++23

include(cmake/Warnings.cmake)
include(cmake/Sanitizers.cmake)

# Shared helpers (include/aoc/aoc.hpp), header-only.
add_library(aoc INTERFACE)
target_include_directories(aoc INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
# Where a day looks for its input when run with no arguments.
target_compile_definitions(aoc INTERFACE AOC_INPUT_DIR="${CMAKE_CURRENT_SOURCE_DIR}/inputs")

enable_testing()

# One executable per days/dayNN/ directory. CONFIGURE_DEPENDS re-runs the glob
# on every build, so a day made by scripts/new_day.sh is picked up without
# re-configuring by hand.
file(GLOB _aoc_day_dirs CONFIGURE_DEPENDS LIST_DIRECTORIES true
     "${CMAKE_CURRENT_SOURCE_DIR}/days/day[0-9][0-9]")

foreach(dir IN LISTS _aoc_day_dirs)
    get_filename_component(day "${dir}" NAME)   # day01
    add_executable(${day} "${dir}/${day}.cpp")
    target_link_libraries(${day} PRIVATE aoc aoc_warnings aoc_sanitizers)

    # Example test: runs the day on inputs/dayNN.example.txt and compares
    # against days/dayNN/example.ans (line 1 = part 1, line 2 = part 2,
    # "?" = not known yet, skip).
    add_test(NAME ${day}_example
             COMMAND ${CMAKE_COMMAND}
                     -DEXE=$<TARGET_FILE:${day}>
                     -DINPUT=${CMAKE_CURRENT_SOURCE_DIR}/inputs/${day}.example.txt
                     -DANSWERS=${dir}/example.ans
                     -P ${CMAKE_CURRENT_SOURCE_DIR}/cmake/CheckAnswers.cmake)

    # Optional reference solution, days/dayNN/dayNN.solutions.cpp (gitignored,
    # so only built where it exists). Checked against the same example answers.
    if(EXISTS "${dir}/${day}.solutions.cpp")
        add_executable(${day}_solutions "${dir}/${day}.solutions.cpp")
        target_link_libraries(${day}_solutions PRIVATE aoc aoc_warnings aoc_sanitizers)
        add_test(NAME ${day}_solutions_example
                 COMMAND ${CMAKE_COMMAND}
                         -DEXE=$<TARGET_FILE:${day}_solutions>
                         -DINPUT=${CMAKE_CURRENT_SOURCE_DIR}/inputs/${day}.example.txt
                         -DANSWERS=${dir}/example.ans
                         -P ${CMAKE_CURRENT_SOURCE_DIR}/cmake/CheckAnswers.cmake)
    endif()
endforeach()
