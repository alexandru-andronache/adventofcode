#include "file.h"
#include "utilities.h"
#include <vector>

#include <fmt/printf.h>

#ifdef TESTING
#include <gtest/gtest.h>
#endif

namespace aoc2026_day04 {
    bool isSol(const std::string& line, int l) {
        for (int i = 0; i < l; ++i) {
            char sol = line[i];
            for (int j = i; j < line.size(); j += l) {
                if (sol == '?' && line[j] != '?') {
                    sol = line[j];
                }
                if (line[j] != '?' && line[j] != sol) {
                    return false;
                }
            }
        }
        return true;
    }

    int part_1(std::string_view path) {
        std::vector<std::string> lines = file::readFileAsArrayString(path);
        int result = 0;

        for (const auto& line : lines) {
            for (int i = 1; i <= line.size(); ++i) {
                if (isSol(line, i)) {
                    result += i;
                    break;
                }
            }
        }

        return result;
    }

    int part_2(std::string_view path) {
        std::vector<std::string> lines = file::readFileAsArrayString(path);
        std::string l;
        for (const auto& line : lines) {
            l += line;
        }

        for (int i = 1; i <= l.size(); ++i) {
            if (isSol(l, i)) {
                return i;
            }
        }
        return 0;
    }
}

#ifdef TESTING
    TEST(Test2026Day04, part_1_test) {
        ASSERT_EQ(aoc2026_day04::part_1("../2026/day04/input_test.in"), 16);
    }

    TEST(Test2026Day04, part_1_real_test) {
        ASSERT_EQ(aoc2026_day04::part_1("../2026/day04/input.in"), 7862);
    }

    TEST(Test2026Day04, part_2_test) {
        ASSERT_EQ(aoc2026_day04::part_2("../2026/day04/input_test2.in"), 16);
    }

    TEST(Test2026Day04, part_2_real_test) {
        ASSERT_EQ(aoc2026_day04::part_2("../2026/day04/input.in"), 1749);
    }
#endif

#ifndef TESTING
int main() {
    fmt::print("Part 1: {}\n", aoc2026_day04::part_1("../2026/day04/input.in"));
    fmt::print("Part 2: {}\n", aoc2026_day04::part_2("../2026/day04/input.in"));

    return 0;
}
#endif
