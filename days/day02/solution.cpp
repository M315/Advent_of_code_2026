// Advent of Code 2026 - Day 02
// https://adventofcode.com/2026/day/2
#include "aoc.hpp"

using namespace std;
using namespace aoc;

const string WAYPOINTS = "roygbv";

i64 part1(const string& program) {
    i64 pos = 0;
    for (auto c: program) { while (WAYPOINTS[++pos % WAYPOINTS.size()] != c); }
    return pos;
}

i64 part2(const string& program) {
    std::unordered_set<char> unique;
    for (auto c: program) { unique.insert(c); }
    unique.erase('r');
    i64 ans = (program.size() - unique.size()) * 6;
    int i = WAYPOINTS.size();
    while (unique.size() > 0) {
        for (int j = i; j >= 0; --j) {
            if (unique.contains(WAYPOINTS[j % WAYPOINTS.size()])) {
                ans += j + WAYPOINTS.size() - i;
                i = j % WAYPOINTS.size() + WAYPOINTS.size();
                break;
            }
        }
        unique.erase(WAYPOINTS[i % WAYPOINTS.size()]);
    }
    return ans;
}

int main(int argc, char** argv) {
    return run(argc, argv, AOC_DIR, part1, part2);
}
