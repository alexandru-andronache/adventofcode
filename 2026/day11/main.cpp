#include <iostream>
#include <ostream>

#include "file.h"
#include "utilities.h"
#include <algorithm>
#include <numeric>
#include <vector>

#include <fmt/printf.h>

#ifdef TESTING
#include <gtest/gtest.h>
#endif

namespace aoc2026_day11 {
    long long part_1(std::string_view path) {
        std::vector<std::string> lines = file::readFileAsArrayString(path);
        long long result = 2026;

        for (const auto& line : lines) {
            std::vector<std::string> tokens = utils::splitString(line, " ");
            if (tokens.size() <= 5) {
                if (tokens[3] == "+") {
                    result = result + std::stoll(tokens[4]);
                }
                else if (tokens[3] == "-") {
                    result = std::stoll(tokens[2]) - result;
                }
            }
            else {
                if (tokens[7] == ">") {
                    if (result > std::stoll(tokens[8])) {
                        if (tokens[3] == "+") {
                            result = result + std::stoll(tokens[4]);
                        }
                        else if (tokens[3] == "-") {
                            result = std::stoll(tokens[2]) - result;
                        }
                    }
                }
                else {
                    if (result < std::stoll(tokens[8])) {
                        if (tokens[3] == "+") {
                            result = result + std::stoll(tokens[4]);
                        }
                        else if (tokens[3] == "-") {
                            result = std::stoll(tokens[2]) - result;
                        }
                    }
                }
            }
        }

        return result;
    }

    long long part_2(std::string_view path) {
        std::vector<std::string> lines = file::readFileAsArrayString(path);
        using interval = std::pair<long long, long long>;
        long long inf = std::numeric_limits<long long>::max() - 1;

        auto normalize = [](std::vector<interval> v) {
            std::erase_if(v, [](const interval& i) { return i.first > i.second; });
            std::ranges::sort(v);
            std::vector<interval> merged;
            for (const auto& i : v) {
                if (!merged.empty() && i.first <= merged.back().second + 1) {
                    merged.back().second = std::max(merged.back().second, i.second);
                }
                else {
                    merged.push_back(i);
                }
            }
            return merged;
        };

        // to do move this to common place
        auto intersect = [](const std::vector<interval>& v, long long lo, long long hi) {
            std::vector<interval> r;
            for (const auto& i : v) r.emplace_back(std::max(i.first, lo), std::min(i.second, hi));
            return r;
        };

        std::vector<interval> values = {{2026, 2026}};
        for (int i = lines.size() - 1; i >= 0; i--) {
            std::vector<std::string> tokens = utils::splitString(lines[i], " ");
            bool add = tokens[2] == "acc";
            long long x = std::stoll(add ? tokens[4] : tokens[2]);
            if (!add && tokens[3] != "-") continue;

            std::vector<interval> before;
            for (const auto& v : values) {
                before.push_back(add ? interval{v.first - x, v.second - x} : interval{x - v.second, x - v.first});
            }

            long long lo = -inf, hi = inf;
            if (tokens.size() > 5) {
                long long y = std::stoll(tokens[8]);
                if (tokens[7] == ">") lo = y + 1;
                else hi = y - 1;
            }

            std::vector<interval> result = intersect(normalize(before), lo, hi);
            if (tokens.size() > 5) {
                for (const auto& i2 : intersect(values, -inf, lo - 1)) result.push_back(i2);
                for (const auto& i2 : intersect(values, hi + 1, inf)) result.push_back(i2);
            }
            values = normalize(result);
        }

        return std::accumulate(values.begin(), values.end(), 0LL, [](long long sum, const interval& v) {
            return sum + v.second - v.first + 1;
        });
    }
}

#ifdef TESTING
    TEST(Test2026Day11, part_1_test) {
        ASSERT_EQ(aoc2026_day11::part_1("../2026/day11/input_test.in"), 3545);
    }

    TEST(Test2026Day11, part_1_real_test) {
        ASSERT_EQ(aoc2026_day11::part_1("../2026/day11/input.in"), 2202994580);
    }

    TEST(Test2026Day11, part_2_test) {
        ASSERT_EQ(aoc2026_day11::part_2("../2026/day11/input_test.in"), 40);
    }

    TEST(Test2026Day11, part_2_real_test) {
        ASSERT_EQ(aoc2026_day11::part_2("../2026/day11/input.in"), 192020677947256);
    }
#endif

#ifndef TESTING
int main() {
    fmt::print("Part 1: {}\n", aoc2026_day11::part_1("../2026/day11/input.in"));
    fmt::print("Part 2: {}\n", aoc2026_day11::part_2("../2026/day11/input.in"));

    return 0;
}
#endif
