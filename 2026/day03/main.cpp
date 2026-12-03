#include "file.h"
#include "utilities.h"
#include <vector>

#include <fmt/printf.h>

#ifdef TESTING
#include <gtest/gtest.h>
#endif

namespace aoc2026_day03 {
    int part_1(std::string_view path) {
        std::vector<std::string> lines = file::readFileAsArrayString(path);
        int result = 0;

        for (int i = 0; i < lines.size(); i++)
        {
            for (int j = 0; j < lines[i].size(); j++)
            {
                if (lines[i][j] != '#') continue;
                for (int k = j + 1; k < lines[i].size(); k++)
                {
                    if (lines[i][k] != '#') continue;
                    int diff = k - j;
                    if (i + diff > lines.size()) continue;
                    if (lines[i + diff][j] == '#' && lines[i + diff][k] == '#')
                    {
                        result++;
                    }
                }
            }
        }

        return result;
    }

    int part_2(std::string_view path) {
        std::vector<std::string> lines = file::readFileAsArrayString(path);
        int result = part_1(path);

        for (int i = 0; i < lines.size(); i++) {
            for (int j = 0; j < lines[i].size(); j++) {
                if (lines[i][j] != '#') continue;
                for (int k = i + 1; k < lines.size(); k++) {
                    for (int l = j + 1; l < lines[i].size(); l++) {
                        if (lines[k][l] != '#') continue;
                        const int r = k - i;
                        const int c = l - j;
                        if (k + c > lines.size()) continue;
                        if (l - r < 0) continue;
                        if (i + c > lines.size()) continue;
                        if (j - r < 0) continue;
                        if (lines[k + c][l - r] == '#' && lines[i + c][j - r] == '#') {
                            result++;
                        }
                    }
                }
            }
        }

        return result;
    }
}

#ifdef TESTING
    TEST(Test2026Day03, part_1_test) {
        ASSERT_EQ(aoc2026_day03::part_1("../2026/day03/input_test.in"), 5);
    }

    TEST(Test2026Day03, part_1_real_test) {
        ASSERT_EQ(aoc2026_day03::part_1("../2026/day03/input.in"), 347);
    }

    TEST(Test2026Day03, part_2_test) {
        ASSERT_EQ(aoc2026_day03::part_2("../2026/day03/input_test2.in"), 1);
    }

    TEST(Test2026Day03, part_2_test_2) {
        ASSERT_EQ(aoc2026_day03::part_2("../2026/day03/input_test3.in"), 5);
    }

    TEST(Test2026Day03, part_2_real_test) {
        ASSERT_EQ(aoc2026_day03::part_2("../2026/day03/input.in"), 1579);
    }
#endif

#ifndef TESTING
int main() {
    fmt::print("Part 1: {}\n", aoc2026_day03::part_1("../2026/day03/input.in"));
    fmt::print("Part 2: {}\n", aoc2026_day03::part_2("../2026/day03/input.in"));

    return 0;
}
#endif
