// Advent of Code 2026 - Day 01
// https://adventofcode.com/2026/day/1
#include "aoc.hpp"

using namespace std;
using namespace aoc;

inline int parse_int_unchecked(std::string_view sv) {
    int v;
    std::from_chars(sv.data(), sv.data() + sv.size(), v);
    return v;
}

i64 part1(const string& input) {
    unordered_map<int, int> counts;
    for (auto l: split(input, "\n")) { counts[parse_int_unchecked(l)]++; }
    auto v = counts | std::ranges::to<std::vector<std::pair<int, int>>>();
    std::ranges::sort(v, std::greater{}, &std::pair<int, int>::second);
    return std::ranges::fold_left(v | std::views::take(3), 1, [](auto a, auto b) { return a * b.first; });
}

i64 part2(const string& input) {
    unordered_map<int, int> counts;
    for (auto l: split(input, "\n")) { counts[parse_int_unchecked(l)]++; }
    auto v = counts | std::ranges::to<std::vector<std::pair<int, int>>>();
    std::ranges::sort(v, std::less{}, &std::pair<int, int>::second);
    return std::ranges::fold_left(v | std::views::take(3), 1, [](auto a, auto b) { return a * b.first; });
}

int main(int argc, char** argv) {
    return run(argc, argv, AOC_DIR, part1, part2);
}
