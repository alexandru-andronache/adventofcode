#include "file.h"
#include "utilities.h"
#include <vector>

#include <fmt/printf.h>

#ifdef TESTING
#include <gtest/gtest.h>
#endif

namespace aoc2026_day02 {
    int part_1(std::string_view path) {
        const std::string input = file::readFileAsString(path);
        int result = 0;
        const std::vector<char> order = {'r', 'o', 'y', 'g', 'b', 'v'};
        int i = 0;

        for (const auto& c : input) {
            do
            {
                i = (i + 1) % order.size();
                result++;
            }
            while (order[i] != c);
        }
        return result;
    }

    int part_2(std::string_view path) {
        std::string input = file::readFileAsString(path);
        int result = 0;
        std::vector<char> order = {'r', 'o', 'y', 'g', 'b', 'v'};
        std::vector<int> nr = {0, 0, 0, 0, 0, 0};
        for (const auto& c : input)
        {
            for (int i = 0; i < order.size(); i++)
            {
                if (order[i] == c) {
                    nr[i]++;
                    break;
                }
            }
        }

        result = result + 6 * nr[0]; // use all r;

        int current = 6;

        for (int i = 5; i > 0; i--)
        {
            if (nr[i] != 0) {
                result += 5 - (current - i - 1);
                result += 6 * (nr[i] - 1);
                current = i;
            }
        }

        return result;

    }
}

#ifdef TESTING
    TEST(Test2026Day02, part_1_test) {
        ASSERT_EQ(aoc2026_day02::part_1("../2026/day02/input_test.in"), 11);
    }

    TEST(Test2026Day02, part_1_test_2) {
        ASSERT_EQ(aoc2026_day02::part_1("../2026/day02/input_test2.in"), 30);
    }

    TEST(Test2026Day02, part_1_real_test) {
        ASSERT_EQ(aoc2026_day02::part_1("../2026/day02/input.in"), 3773);
    }

    TEST(Test2026Day02, part_2_test) {
        ASSERT_EQ(aoc2026_day02::part_2("../2026/day02/input_test3.in"), 33);
    }

    TEST(Test2026Day02, part_2_test_2) {
        ASSERT_EQ(aoc2026_day02::part_2("../2026/day02/input_test4.in"), 103);
    }

    TEST(Test2026Day02, part_2_test_3) {
        ASSERT_EQ(aoc2026_day02::part_2("../2026/day02/input_test5.in"), 55);
    }

    TEST(Test2026Day02, part_2_test_4) {
        ASSERT_EQ(aoc2026_day02::part_2("../2026/day02/input_test6.in"), 32);
    }

    TEST(Test2026Day02, part_2_real_test) {
        ASSERT_EQ(aoc2026_day02::part_2("../2026/day02/input.in"), 6151);
    }
#endif

#ifndef TESTING
int main() {
    fmt::print("Part 1: {}\n", aoc2026_day02::part_1("../2026/day02/input.in"));
    fmt::print("Part 2: {}\n", aoc2026_day02::part_2("../2026/day02/input.in"));

    return 0;
}
#endif
