#!/usr/bin/env bash
# Build and run a day.
#   scripts/run.sh 3            -> runs on days/day03/input.txt
#   scripts/run.sh 3 example    -> runs on days/day03/example.txt
#   scripts/run.sh 3 path/file  -> runs on any file
# BUILD_TYPE=Debug scripts/run.sh 3   -> build with sanitizers
set -euo pipefail
cd "$(dirname "$0")/.."

[[ $# -ge 1 ]] || { echo "usage: $0 <day> [example|file]"; exit 1; }
dd=$(printf "%02d" "$((10#$1))")
build="build/${BUILD_TYPE:-Release}"

cmake -S . -B "$build" -DCMAKE_BUILD_TYPE="${BUILD_TYPE:-Release}" > /dev/null
cmake --build "$build" --target "day$dd" -j

arg=()
if [[ $# -ge 2 ]]; then
  if [[ "$2" == "example" ]]; then arg=("days/day$dd/example.txt"); else arg=("$2"); fi
fi
"$build/day$dd" "${arg[@]}"
