#include "file.h"
#include "utilities.h"
#include <cmath>
#include <vector>

#include <fmt/printf.h>

#ifdef TESTING
#include <gtest/gtest.h>
#endif

namespace aoc2026_day08 {
    char letter(std::string_view seed, unsigned long long pos) {
        unsigned long long size = seed.size();
        while (pos >= size) {
            unsigned long long k = static_cast<long long>(std::sqrt(2.0 * static_cast<double>(pos - size)));
            while (size + k * (k + 1) / 2 <= pos) k++;
            while (k > 1 && size + k * (k - 1) / 2 > pos) k--;
            unsigned long long offset = pos - (size + k * (k - 1) / 2);
            pos = 2 * k - 2 - offset;
        }
        return seed[pos];
    }

    std::string solve(std::string_view path, unsigned long long extra = 0) {
        std::vector<std::string> lines = file::readFileAsArrayString(path);
        std::string seed;
        {
            std::vector<std::string> parts = utils::splitString(lines[0], ": ");
            seed = parts[1];
        }
        int start, size;
        {
            std::vector<std::string> parts = utils::splitString(lines[1], ": ");
            start = std::stoi(parts[2]);
        }
        {
            std::vector<std::string> parts = utils::splitString(lines[2], ": ");
            size = std::stoi(parts[2]);
        }

        std::string result;
        for (int i = 0; i < size; i++) {
            result += letter(seed, extra + start - 1 + i);
        }

        return result;
    }

    std::string part_1(std::string_view path) {
        return solve(path);
    }

    std::string part_2(std::string_view path) {
        return solve(path, 100000000000000LL);
    }
}

#ifdef TESTING
    TEST(Test2026Day08, part_1_test) {
        ASSERT_EQ(aoc2026_day08::part_1("../2026/day08/input_test.in"), "dceacbed");
    }

    TEST(Test2026Day08, part_1_real_test) {
        ASSERT_EQ(aoc2026_day08::part_1("../2026/day08/input.in"), "dthdmkthbqmktvth");
    }

    TEST(Test2026Day08, part_2_test) {
        ASSERT_EQ(aoc2026_day08::part_2("../2026/day08/input_test.in"), "edebcaac");
    }

    TEST(Test2026Day08, part_2_real_test) {
        ASSERT_EQ(aoc2026_day08::part_2("../2026/day08/input.in"), "qtktvdbqmkhtvdbq");
    }
#endif

#ifndef TESTING
int main() {
    fmt::print("Part 1: {}\n", aoc2026_day08::part_1("../2026/day08/input.in"));
    fmt::print("Part 2: {}\n", aoc2026_day08::part_2("../2026/day08/input.in"));

    return 0;
}
#endif
