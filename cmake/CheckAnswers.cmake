# Run as a script: cmake -DEXE=<binary> -DINPUT=<file> -DANSWERS=<file> -P CheckAnswers.cmake
# Used by the dayNN_example tests. ANSWERS holds the expected part 1 answer on
# line 1 and part 2 on line 2; "?" (or a missing line) skips that part.

if(NOT EXISTS "${INPUT}")
    message(FATAL_ERROR "missing example input: ${INPUT}\n"
                        "Paste the puzzle's example into it.")
endif()
if(NOT EXISTS "${ANSWERS}")
    message(FATAL_ERROR "missing answers file: ${ANSWERS}")
endif()

execute_process(COMMAND "${EXE}" "${INPUT}"
    RESULT_VARIABLE result
    OUTPUT_VARIABLE out)   # stderr (timings) goes straight through

if(NOT result EQUAL 0)
    message(FATAL_ERROR "program exited with ${result}\nOutput:\n${out}")
endif()

file(STRINGS "${ANSWERS}" expected)
set(failed FALSE)
foreach(part IN ITEMS 1 2)
    math(EXPR idx "${part} - 1")
    list(LENGTH expected n)
    if(idx GREATER_EQUAL n)
        continue()
    endif()
    list(GET expected ${idx} want)
    string(STRIP "${want}" want)
    if(want STREQUAL "?" OR want STREQUAL "")
        message(STATUS "part ${part}: skipped")
        continue()
    endif()

    string(REGEX MATCH "part${part}: ([^\n]*)" _ "${out}")
    set(got "${CMAKE_MATCH_1}")
    if(got STREQUAL want)
        message(STATUS "part ${part}: ${got} (ok)")
    else()
        message(SEND_ERROR "part ${part}: expected ${want}, got '${got}'")
        set(failed TRUE)
    endif()
endforeach()

if(failed)
    message(FATAL_ERROR "Output:\n${out}")
endif()
