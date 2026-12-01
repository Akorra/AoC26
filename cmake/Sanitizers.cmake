# aoc_sanitizers: sanitizer flags for OUR targets only. Link it PRIVATE.
# Which sanitizers are on is chosen by the preset, e.g.
#   -DAOC_SANITIZERS="address;undefined"
# Empty (the default) means no sanitizers: release.

set(AOC_SANITIZERS "" CACHE STRING
    "Sanitizers for our own targets, ;-separated (e.g. address;undefined)")

add_library(aoc_sanitizers INTERFACE)

if(AOC_SANITIZERS)
    if(MSVC)
        message(FATAL_ERROR "AOC_SANITIZERS is only wired up for GCC/Clang")
    endif()

    # "address;undefined" -> "address,undefined"
    list(JOIN AOC_SANITIZERS "," _aoc_san_list)

    set(_aoc_san_flags
        -fsanitize=${_aoc_san_list}
        -fno-sanitize-recover=all   # UBSan: abort on the first error instead of print-and-continue
        -fno-omit-frame-pointer)    # readable stack traces in sanitizer reports

    # Both lines: compile inserts the checks, link pulls in the runtime.
    target_compile_options(aoc_sanitizers INTERFACE ${_aoc_san_flags})
    target_link_options(aoc_sanitizers INTERFACE ${_aoc_san_flags})

    message(STATUS "aoc: sanitizers enabled: ${_aoc_san_list}")
endif()
