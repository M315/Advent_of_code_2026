// Shared helpers for Advent of Code 2026.
#pragma once

#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <deque>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <ranges>
#include <regex>
#include <set>
#include <sstream>
#include <stack>
#include <string>
#include <string_view>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace aoc {

using i64 = long long;
using u64 = unsigned long long;

// ---------------------------------------------------------------- input ----

inline std::string read_file(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        std::cerr << "Cannot open input file: " << path << '\n';
        std::exit(1);
    }
    std::stringstream ss;
    ss << in.rdbuf();
    std::string s = ss.str();
    s.erase(std::remove(s.begin(), s.end(), '\r'), s.end());
    while (!s.empty() && s.back() == '\n') s.pop_back();
    return s;
}

// Split on a delimiter string. Keeps empty pieces.
inline std::vector<std::string> split(const std::string& s, const std::string& delim) {
    std::vector<std::string> out;
    size_t start = 0, pos;
    while ((pos = s.find(delim, start)) != std::string::npos) {
        out.push_back(s.substr(start, pos - start));
        start = pos + delim.size();
    }
    out.push_back(s.substr(start));
    return out;
}

inline std::vector<std::string> lines(const std::string& s) { return split(s, "\n"); }

// Blocks separated by blank lines.
inline std::vector<std::string> blocks(const std::string& s) { return split(s, "\n\n"); }

// Split on whitespace.
inline std::vector<std::string> words(const std::string& s) {
    std::vector<std::string> out;
    std::istringstream in(s);
    for (std::string w; in >> w;) out.push_back(w);
    return out;
}

inline std::string trim(const std::string& s) {
    const char* ws = " \t\n\r";
    size_t b = s.find_first_not_of(ws);
    if (b == std::string::npos) return "";
    size_t e = s.find_last_not_of(ws);
    return s.substr(b, e - b + 1);
}

// Extract every (optionally negative) integer in a string: "x=-3, y=12" -> {-3, 12}.
inline std::vector<i64> ints(const std::string& s, bool allow_negative = true) {
    std::vector<i64> out;
    for (size_t i = 0; i < s.size();) {
        bool neg = allow_negative && s[i] == '-' && i + 1 < s.size() && std::isdigit((unsigned char)s[i + 1]);
        if (neg || std::isdigit((unsigned char)s[i])) {
            size_t j = i + (neg ? 1 : 0);
            i64 v = 0;
            while (j < s.size() && std::isdigit((unsigned char)s[j])) v = v * 10 + (s[j++] - '0');
            out.push_back(neg ? -v : v);
            i = j;
        } else {
            ++i;
        }
    }
    return out;
}

// ----------------------------------------------------------------- grid ----

struct Point {
    i64 r = 0, c = 0;
    Point operator+(const Point& o) const { return {r + o.r, c + o.c}; }
    Point operator-(const Point& o) const { return {r - o.r, c - o.c}; }
    Point operator*(i64 k) const { return {r * k, c * k}; }
    Point& operator+=(const Point& o) { r += o.r; c += o.c; return *this; }
    auto operator<=>(const Point&) const = default;
    Point turn_right() const { return {c, -r}; }
    Point turn_left() const { return {-c, r}; }
};

inline i64 manhattan(const Point& a, const Point& b) { return std::abs(a.r - b.r) + std::abs(a.c - b.c); }

inline std::ostream& operator<<(std::ostream& os, const Point& p) { return os << '(' << p.r << ',' << p.c << ')'; }

// Up, right, down, left (clockwise).
inline constexpr std::array<Point, 4> DIRS4{{{-1, 0}, {0, 1}, {1, 0}, {0, -1}}};
inline constexpr std::array<Point, 8> DIRS8{{{-1, 0}, {-1, 1}, {0, 1}, {1, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, -1}}};

struct Grid {
    std::vector<std::string> g;
    i64 rows = 0, cols = 0;

    Grid() = default;
    explicit Grid(const std::string& text) : g(lines(text)) {
        rows = (i64)g.size();
        cols = rows ? (i64)g[0].size() : 0;
    }
    bool in(const Point& p) const { return p.r >= 0 && p.c >= 0 && p.r < rows && p.c < cols; }
    char& operator[](const Point& p) { return g[p.r][p.c]; }
    char operator[](const Point& p) const { return g[p.r][p.c]; }
    char at(const Point& p, char fallback = '\0') const { return in(p) ? g[p.r][p.c] : fallback; }

    std::optional<Point> find(char ch) const {
        for (i64 r = 0; r < rows; ++r)
            for (i64 c = 0; c < cols; ++c)
                if (g[r][c] == ch) return Point{r, c};
        return std::nullopt;
    }
    std::vector<Point> find_all(char ch) const {
        std::vector<Point> out;
        for (i64 r = 0; r < rows; ++r)
            for (i64 c = 0; c < cols; ++c)
                if (g[r][c] == ch) out.push_back({r, c});
        return out;
    }
    void print() const {
        for (auto& row : g) std::cout << row << '\n';
    }
};

// ----------------------------------------------------------------- math ----

inline i64 mod(i64 a, i64 m) { return ((a % m) + m) % m; }
inline i64 lcm(i64 a, i64 b) { return a / std::gcd(a, b) * b; }

// ---------------------------------------------------------------- debug ----

template <typename T>
std::ostream& operator<<(std::ostream& os, const std::vector<T>& v) {
    os << '[';
    for (size_t i = 0; i < v.size(); ++i) os << (i ? ", " : "") << v[i];
    return os << ']';
}

}  // namespace aoc

// Hashes so Point / pairs can be used in unordered containers.
template <>
struct std::hash<aoc::Point> {
    size_t operator()(const aoc::Point& p) const noexcept {
        return std::hash<long long>()(p.r * 1'000'003LL ^ p.c);
    }
};
template <typename A, typename B>
struct std::hash<std::pair<A, B>> {
    size_t operator()(const std::pair<A, B>& p) const noexcept {
        size_t h = std::hash<A>()(p.first);
        return h ^ (std::hash<B>()(p.second) + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2));
    }
};

// ---------------------------------------------------------------- runner ----

namespace aoc {

// Runs both parts on the file given as argv[1] (default: input.txt next to the source),
// printing answers and timings.
template <typename F1, typename F2>
int run(int argc, char** argv, const std::string& default_dir, F1 part1, F2 part2) {
    std::string path = argc > 1 ? argv[1] : default_dir + "/input.txt";
    const std::string input = read_file(path);

    auto time = [&](const char* name, auto&& fn) {
        auto t0 = std::chrono::steady_clock::now();
        auto ans = fn(input);
        auto t1 = std::chrono::steady_clock::now();
        double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        std::cout << name << ": " << ans << "   (" << ms << " ms)\n";
    };
    std::cout << "Input: " << path << '\n';
    time("Part 1", part1);
    time("Part 2", part2);
    return 0;
}

}  // namespace aoc

// Directory of the solution source file, so inputs are found regardless of cwd.
#define AOC_DIR (std::string(__FILE__).substr(0, std::string(__FILE__).find_last_of("/\\")))
