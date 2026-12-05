// Advent of Code 2026 - Day 03
// https://adventofcode.com/2026/day/3
#include "aoc.hpp"

using namespace std;
using namespace aoc;

i64 part1(const string& input) {
    auto grid = split(input, "\n");
    i64 count = 0;
    for (size_t l = 1; l <= grid.size(); l++) {
        for (size_t i = 0; i < grid[0].size() - l; i++) {
            for (size_t j = 0; j < grid.size() - l; j++) {
                if (
                    grid[i][j] == '#'
                    && grid[i][j + l] == '#'
                    && grid[i + l][j] == '#'
                    && grid[i + l][j + l] == '#'
                ) count++;
            }
        }
    }
    return count;
}

i64 part2(const string& input) {
    auto grid = split(input, "\n");
    i64 count = 0;
    for (size_t l = 1; l <= grid.size(); l++) {
        for (size_t r = 0; r < l; r++) {
            for (size_t i = 0; i < grid[0].size() - l; i++) {
                for (size_t j = 0; j < grid.size() - l; j++) {
                    if (
                        grid[i][j + r] == '#'
                        && grid[i + r][j + l] == '#'
                        && grid[i + l - r][j] == '#'
                        && grid[i + l][j + l - r] == '#'
                    ) count++;
                }
            }
        }
    }
    return count;
}

int main(int argc, char** argv) {
    return run(argc, argv, AOC_DIR, part1, part2);
}
