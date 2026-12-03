#pragma once
// Shared helpers for the day solutions. Small on purpose: add to it as
// puzzles show what keeps coming back.

#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <format>
#include <fstream>
#include <functional>
#include <print>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace aoc {

using i32 = std::int32_t;
using u32 = std::uint32_t;
using i64 = std::int64_t;
using u64 = std::uint64_t;

// --- input -----------------------------------------------------------------

inline auto read_file(const std::string& path) -> std::string {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        throw std::runtime_error("cannot open " + path);
    }
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

// Split on a delimiter. Views point into `s`, which must outlive them.
// Trailing empty pieces are dropped (inputs end with '\n').
inline auto split(std::string_view s, std::string_view delim) -> std::vector<std::string_view> {
    std::vector<std::string_view> out;
    std::size_t start = 0;
    while (true) {
        const auto pos = s.find(delim, start);
        if (pos == std::string_view::npos) {
            out.push_back(s.substr(start));
            break;
        }
        out.push_back(s.substr(start, pos - start));
        start = pos + delim.size();
    }
    while (!out.empty() && out.back().empty()) {
        out.pop_back();
    }
    return out;
}

inline auto lines(std::string_view s) -> std::vector<std::string_view> { return split(s, "\n"); }

// Blank-line separated blocks.
inline auto blocks(std::string_view s) -> std::vector<std::string_view> { return split(s, "\n\n"); }

// Every integer in `s`, in order. A '-' directly before a digit makes it negative.
inline auto ints(std::string_view s) -> std::vector<i64> {
    std::vector<i64> out;
    for (std::size_t i = 0; i < s.size();) {
        const bool neg = s[i] == '-' && i + 1 < s.size() && s[i + 1] >= '0' && s[i + 1] <= '9';
        if (neg || (s[i] >= '0' && s[i] <= '9')) {
            if (neg) {
                ++i;
            }
            i64 v = 0;
            while (i < s.size() && s[i] >= '0' && s[i] <= '9') {
                v = v * 10 + (s[i] - '0');
                ++i;
            }
            out.push_back(neg ? -v : v);
        } else {
            ++i;
        }
    }
    return out;
}

// --- 2D grids --------------------------------------------------------------

struct Point {
    i64 r = 0;
    i64 c = 0;
    friend constexpr auto operator+(Point a, Point b) -> Point { return {a.r + b.r, a.c + b.c}; }
    friend constexpr auto operator-(Point a, Point b) -> Point { return {a.r - b.r, a.c - b.c}; }
    friend constexpr auto operator==(Point, Point) -> bool = default;
    friend constexpr auto operator<=>(Point, Point) = default;
};

inline constexpr std::array<Point, 4> dirs4{{{-1, 0}, {0, 1}, {1, 0}, {0, -1}}};  // N E S W
inline constexpr std::array<Point, 8> dirs8{{{-1, 0}, {-1, 1}, {0, 1}, {1, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, -1}}};

// Character grid, rows as strings.
struct Grid {
    std::vector<std::string> cells;

    static auto parse(std::string_view s) -> Grid {
        Grid g;
        for (auto line : lines(s)) {
            g.cells.emplace_back(line);
        }
        return g;
    }

    [[nodiscard]] auto rows() const -> i64 { return static_cast<i64>(cells.size()); }
    [[nodiscard]] auto cols() const -> i64 { return cells.empty() ? 0 : static_cast<i64>(cells.front().size()); }
    [[nodiscard]] auto in_bounds(Point p) const -> bool { return p.r >= 0 && p.c >= 0 && p.r < rows() && p.c < cols(); }

    [[nodiscard]] auto operator[](Point p) -> char& { return cells[static_cast<std::size_t>(p.r)][static_cast<std::size_t>(p.c)]; }
    [[nodiscard]] auto operator[](Point p) const -> char { return cells[static_cast<std::size_t>(p.r)][static_cast<std::size_t>(p.c)]; }

    // First cell holding `ch`, or {-1, -1}.
    [[nodiscard]] auto find(char ch) const -> Point {
        for (i64 r = 0; r < rows(); ++r) {
            for (i64 c = 0; c < cols(); ++c) {
                if ((*this)[{r, c}] == ch) {
                    return {r, c};
                }
            }
        }
        return {-1, -1};
    }
};

// --- runner ----------------------------------------------------------------

// main() for a day: reads argv[1] (default inputs/dayNN.txt), runs both parts,
// prints "partN: <answer>" on stdout and timings on stderr. The tests parse
// stdout, so keep debug prints on stderr.
template <typename P1, typename P2>
auto run(int argc, char** argv, int day, P1 part1, P2 part2) -> int {
    try {
        const std::string path = argc > 1 ? argv[1] : std::format("{}/day{:02}.txt", AOC_INPUT_DIR, day);
        const std::string input = read_file(path);

        auto timed = [&](int n, auto&& part) {
            const auto t0 = std::chrono::steady_clock::now();
            const auto answer = std::invoke(part, std::string_view{input});
            const auto t1 = std::chrono::steady_clock::now();
            std::println("part{}: {}", n, answer);
            std::println(stderr, "  ({:.3f} ms)", std::chrono::duration<double, std::milli>(t1 - t0).count());
        };
        timed(1, part1);
        timed(2, part2);
        return EXIT_SUCCESS;
    } catch (const std::exception& e) {
        std::println(stderr, "error: {}", e.what());
        return EXIT_FAILURE;
    }
}

}  // namespace aoc
