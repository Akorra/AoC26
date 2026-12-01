# Advent of Code 2026

C++23 solutions, one executable per day.

## New day

```sh
scripts/new_day.sh 3        # days/day03/ + inputs/day03.example.txt (+ input if a cookie is set)
```

Paste the puzzle's example into `inputs/dayNN.example.txt` and its answers
into `days/dayNN/example.ans` (line 1 = part 1, line 2 = part 2, `?` = skip).

For the real input to download automatically, put your adventofcode.com
`session` cookie in `.aoc_session` (gitignored) or `$AOC_SESSION`.

## Build and run

```sh
cmake --workflow --preset debug          # configure + build + example tests (ASan/UBSan)
build/debug/day03                        # run on inputs/day03.txt
build/debug/day03 path/to/other.txt      # run on another file
ctest --preset debug -R day03            # just one day's example test

cmake --workflow --preset release        # -O3 when a part is slow
```

Presets: `debug` (GCC, ASan + UBSan), `debug-clang`, `release`.
Warnings are on but not errors; `-DAOC_WARNINGS_AS_ERRORS=ON` makes them errors.

New day directories are picked up on the next build, no re-configure needed.

Answers go to stdout as `partN: ...`, timings to stderr. Keep debug prints on
stderr so the example tests can still parse the output.

## Layout

```
include/aoc/aoc.hpp     shared helpers: read_file, lines, blocks, split, ints, Point, Grid, run
days/dayNN/dayNN.cpp    the solution
days/dayNN/example.ans  expected example answers
inputs/                 puzzle inputs and examples (gitignored, AoC asks they not be shared)
scripts/                new_day.sh and the day template
cmake/                  warnings, sanitizers, example-answer checker
```
