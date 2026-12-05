#!/usr/bin/env bash
# Create days/dayXX from the template and (optionally) download the input.
#   scripts/new_day.sh 3
# Set AOC_SESSION to your adventofcode.com session cookie to auto-download input.txt.
set -euo pipefail
cd "$(dirname "$0")/.."

[[ $# -ge 1 ]] || { echo "usage: $0 <day>"; exit 1; }
n=$((10#$1))
dd=$(printf "%02d" "$n")
dir="days/day$dd"

if [[ -e "$dir/solution.cpp" ]]; then
  echo "$dir/solution.cpp already exists, not overwriting."
else
  mkdir -p "$dir"
  sed -e "s/DAYNUM_NOPAD/$n/g" -e "s/DAYNUM/$dd/g" template/solution.cpp > "$dir/solution.cpp"
  touch "$dir/example.txt"
  echo "Created $dir"
fi

if [[ -n "${AOC_SESSION:-}" && ! -s "$dir/input.txt" ]]; then
  curl -fsS -A "github.com/advent-of-code-cpp-template" \
       -H "Cookie: session=$AOC_SESSION" \
       "https://adventofcode.com/2026/day/$n/input" -o "$dir/input.txt" \
    && echo "Downloaded $dir/input.txt" \
    || echo "Could not download input (puzzle not unlocked yet or bad session?)"
fi
