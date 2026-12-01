#include "file.h"
#include "utilities.h"
#include <vector>

#include <fmt/printf.h>

#ifdef TESTING
#include <gtest/gtest.h>
#endif

namespace aoc2026_day01 {
    long long part_1(std::string_view path) {
        const std::vector<int> numbers = file::readFileAsArrayInt(path);
        std::map<int, int> totals;
        std::vector<std::pair<int, int>> v;

        for (const auto& n : numbers) {
            if (totals.contains(n)) {
                totals[n]++;
            }
            else {
                totals[n] = 1;
            }
        }

        for (const auto& n : totals) {
            v.emplace_back(n);
        }

        std::sort(v.begin(), v.end(), [](const std::pair<int, int>& a, const std::pair<int, int>& b){
            return a.second > b.second;
        });

        return v[0].first * v[1].first * v[2].first;
    }

    long long part_2(std::string_view path) {
        const std::vector<int> numbers = file::readFileAsArrayInt(path);
        std::map<int, int> totals;
        std::vector<std::pair<int, int>> v;

        for (const auto& n : numbers) {
            if (totals.contains(n)) {
                totals[n]++;
            }
            else {
                totals[n] = 1;
            }
        }

        for (const auto& n : totals) {
            v.emplace_back(n);
        }

        std::sort(v.begin(), v.end(), [](const std::pair<int, int>& a, const std::pair<int, int>& b){
            return a.second < b.second;
        });

        return v[0].first * v[1].first * v[2].first;
    }
}

#ifdef TESTING
    TEST(Test2026Day01, part_1_test) {
        ASSERT_EQ(aoc2026_day01::part_1("../2026/day01/input_test.in"), 186276);
    }

    TEST(Test2026Day01, part_1_real_test) {
        ASSERT_EQ(aoc2026_day01::part_1("../2026/day01/input.in"), 236505828);
    }

    TEST(Test2026Day01, part_2_test) {
        ASSERT_EQ(aoc2026_day01::part_2("../2026/day01/input_test.in"), 193050);
    }

    TEST(Test2026Day01, part_2_real_test) {
        ASSERT_EQ(aoc2026_day01::part_2("../2026/day01/input.in"), 275757876);
    }
#endif

#ifndef TESTING
int main() {
    fmt::print("Part 1: {}\n", aoc2026_day01::part_1("../2026/day01/input.in"));
    fmt::print("Part 2: {}\n", aoc2026_day01::part_2("../2026/day01/input.in"));

    return 0;
}
#endif
