#!/usr/bin/env bash
# Usage: scripts/new_day.sh <day>
#
# Creates days/dayNN/ from the template (never overwrites), an empty
# inputs/dayNN.example.txt to paste the example into, and downloads
# inputs/dayNN.txt if a session cookie is available:
#   - $AOC_SESSION, or
#   - the file .aoc_session in the repo root (gitignored)
# The cookie is the "session" value from adventofcode.com in your browser.
# AoC asks automated tools to identify themselves: set $AOC_USER_AGENT to
# something with your repo URL or contact info.
set -euo pipefail

if [[ $# -ne 1 || ! $1 =~ ^[0-9]+$ ]]; then
    echo "usage: $0 <day>" >&2
    exit 2
fi

root=$(cd "$(dirname "$0")/.." && pwd)
day=$((10#$1))
nn=$(printf '%02d' "$day")
dir="$root/days/day$nn"
year=2026

if [[ -e $dir ]]; then
    echo "days/day$nn already exists, leaving it alone"
else
    mkdir -p "$dir"
    sed "s/@DAY@/$day/g" "$root/scripts/template.cpp.in" > "$dir/day$nn.cpp"
    printf '?\n?\n' > "$dir/example.ans"
    echo "created days/day$nn/"
fi

example="$root/inputs/day$nn.example.txt"
[[ -e $example ]] || { touch "$example"; echo "created inputs/day$nn.example.txt (paste the example in)"; }

input="$root/inputs/day$nn.txt"
session=${AOC_SESSION:-}
[[ -z $session && -f $root/.aoc_session ]] && session=$(<"$root/.aoc_session")

if [[ -s $input ]]; then
    echo "inputs/day$nn.txt already downloaded"
elif [[ -z $session ]]; then
    echo "no session cookie: save your input to inputs/day$nn.txt by hand"
else
    curl -fsS \
        -A "${AOC_USER_AGENT:-AoC26 scripts/new_day.sh}" \
        -b "session=$session" \
        -o "$input" \
        "https://adventofcode.com/$year/day/$day/input" \
        && echo "downloaded inputs/day$nn.txt" \
        || { rm -f "$input"; echo "download failed (not unlocked yet, or the cookie expired)" >&2; exit 1; }
fi
