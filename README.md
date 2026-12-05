# Advent of Code 2026 — C++

C++20 solutions template. Each day lives in `days/dayXX/solution.cpp` and becomes its own executable `dayXX`.

## Layout

```
common/aoc.hpp          shared helpers (input parsing, Grid/Point, math, runner)
template/solution.cpp   template used for new days
days/dayXX/             solution.cpp, example.txt, input.txt (git-ignored)
scripts/new_day.sh      create a day from the template (+ optional input download)
scripts/run.sh          build & run a day
```

## Usage

```bash
scripts/run.sh 3              # run day 3 on days/day03/input.txt
scripts/run.sh 3 example      # run day 3 on days/day03/example.txt
BUILD_TYPE=Debug scripts/run.sh 3   # build with -g + Address/UB sanitizers
```

Download inputs automatically by exporting your adventofcode.com session cookie:

```bash
export AOC_SESSION=your_cookie_value
scripts/new_day.sh 3
```

Or build everything at once:

```bash
cmake -S . -B build && cmake --build build -j
```

## Helpers in `aoc.hpp`

- `read_file`, `lines`, `blocks` (split on blank lines), `split`, `words`, `trim`
- `ints(s)`: pull out every integer in a string, e.g. `"x=-3,y=12"` → `{-3, 12}`
- `Point`, `DIRS4` / `DIRS8`, `turn_left` / `turn_right`, `manhattan`
- `Grid`: `in(p)`, `g[p]`, `at(p, fallback)`, `find(ch)`, `find_all(ch)`, `print()`
- `std::hash` for `Point` and `std::pair`, so you can use them in `unordered_map`/`unordered_set`
- `mod` (always non-negative), `lcm`, `operator<<` for vectors
- `run(...)` runs both parts and prints the answers with timings
