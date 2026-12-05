#include <iostream>
#include <numeric>
#include <ostream>
#include <set>

#include "file.h"
#include "utilities.h"
#include <vector>

#include <fmt/printf.h>

#ifdef TESTING
#include <gtest/gtest.h>
#endif

namespace aoc2026_day05 {
    int toOctal(int n) {
        int result = 0;
        for (int place = 1; n > 0; n /= 8, place *= 10)
            result += (n % 8) * place;
        return result;
    }

    int process_button(std::string button, int nr) {
        if (button == "[bksp]") {
            return nr / 10;
        }
        if (button == "[oct]") {
            return toOctal(nr);
        }
        if (button[1] == '*') {
            return nr * utils::getNumberWithoutUpdate(button, 2);
        }
        if (button[1] == '/') {
            return nr / utils::getNumberWithoutUpdate(button, 2);
        }
        int i = 1, n = utils::getNumber(button, i);
        if (button[i] == ']') {
            return nr * 10 + n;
        }
        int p = utils::getNumberWithoutUpdate(button, i + 2);
        if (nr == 0) return p;
        int new_nr = 0, power = 1;
        while (nr > 0)
        {
            if (nr % 10 == n)
            {
                new_nr = p * power + new_nr;
            }
            else
            {
                new_nr = (nr % 10) * power + new_nr;
            }
            nr = nr / 10;
            power = power * 10;
        }
        return new_nr;
    }

    int part_1(std::string_view path) {
        std::string input = file::readFileAsString(path);
        std::set<int> seen;

        std::vector<std::string> buttons = utils::splitString(input, " ");

        for (int i = 0; i < buttons.size(); i++)
        {
            int n = process_button(buttons[i], 0);
            seen.insert(n);
            for (int j = 0; j < buttons.size(); j++)
            {
                int p = process_button(buttons[j], n);
                seen.insert(p);
                for (const auto & button : buttons)
                {
                    seen.insert(process_button(button, p));
                }
            }
        }

        return std::accumulate(seen.begin(), seen.end(), 0);
    }

    int part_2(std::string_view path) {
        std::string input = file::readFileAsString(path);

        std::vector<std::string> buttons = utils::splitString(input, " ");

        std::vector<int> states;
        std::set<int> seen;
        states.emplace_back(0);

        while (!states.empty())
        {
            std::vector<int> new_state;
            for (int state : states)
            {
                if (seen.contains(state)) {
                    continue;
                }
                seen.insert(state);
                for (const auto & button : buttons) {
                    int result = process_button(button, state);
                    if (result >= 10000)
                    {
                        continue;
                    }
                    if (!seen.contains(result))
                    {
                        new_state.push_back(result);
                    }
                }
            }
            states = new_state;
        }

        return std::accumulate(seen.begin(), seen.end(), 0);
    }
}

#ifdef TESTING
    TEST(Test2026Day05, part_1_test) {
        ASSERT_EQ(aoc2026_day05::part_1("../2026/day05/input_test.in"), 4268);
    }

    TEST(Test2026Day05, part_1_real_test) {
        ASSERT_EQ(aoc2026_day05::part_1("../2026/day05/input.in"), 27059);
    }

    TEST(Test2026Day05, part_2_test) {
        ASSERT_EQ(aoc2026_day05::part_2("../2026/day05/input_test.in"), 35332647);
    }

    TEST(Test2026Day05, part_2_real_test) {
        ASSERT_EQ(aoc2026_day05::part_2("../2026/day05/input.in"), 41879145);
    }
#endif

#ifndef TESTING
int main() {
    fmt::print("Part 1: {}\n", aoc2026_day05::part_1("../2026/day05/input.in"));
    fmt::print("Part 2: {}\n", aoc2026_day05::part_2("../2026/day05/input.in"));

    return 0;
}
#endif
