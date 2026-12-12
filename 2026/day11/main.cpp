#include <iostream>
#include <ostream>

#include "file.h"
#include "utilities.h"
#include <ranges.h>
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
        const long long inf = std::numeric_limits<long long>::max() - 1;

        // walk the program backwards keeping the set of values the accumulator can have at that point
        aoc::Ranges<long long> values{{2026, 2026}};
        for (int i = lines.size() - 1; i >= 0; i--) {
            std::vector<std::string> tokens = utils::splitString(lines[i], " ");
            const bool add = tokens[2] == "acc";
            const long long x = std::stoll(add ? tokens[4] : tokens[2]);

            // the instruction runs for the values inside [lo, hi] and is skipped outside it
            long long lo = -inf, hi = inf;
            if (tokens.size() > 5) {
                const long long y = std::stoll(tokens[8]);
                if (tokens[7] == ">") lo = y + 1;
                else hi = y - 1;
            }

                const aoc::Ranges<long long> before = add ? values.shift(-x) : values.mirror(x);
            aoc::Ranges<long long> result = before.intersect(lo, hi);
            result.add(values.subtract(lo, hi));
            values = result;
        }

        return values.count();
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
