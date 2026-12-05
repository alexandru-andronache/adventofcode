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
        int result = 0, place = 1;
        for (; n > 0; n /= 8, place *= 10)
            result += (n % 8) * place;
        return result;
    }

    int process_button(std::string button, int nr, bool part2 = false) {
        if (button == "[bksp]") {
            return nr / 10;
        }
        if (button == "[oct]") {
            return toOctal(nr);
        }

        if (button[1] == '*') {
            int n = 0, i = 2;
            while (button[i] >= '0' && button[i] <= '9') {
                n = n * 10 + button[i] - '0';
                i++;
            }
            return nr * n;
        }

        if (button[1] == '/') {
            int n = 0, i = 2;
            while (button[i] >= '0' && button[i] <= '9') {
                n = n * 10 + button[i] - '0';
                i++;
            }
            return nr / n;
        }


        int i = 1, n = 0;
        while (button[i] >= '0' && button[i] <= '9')
        {
            n = n * 10 + button[i] - '0';
            i++;
        }
        if (button[i] == ']') {
            if (nr == 0)
            {
                return n;
            }
            return nr * 10 + n;
        }

        i = i + 2;

        int p = 0;
        while (button[i] >= '0' && button[i] <= '9')
        {
            p = p * 10 + button[i] - '0';
            i++;
        }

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

        for (int i = 0; i < buttons.size(); i++) {
            int p = process_button(buttons[i], 0);
            // std::cout << "0 -> " << buttons[i] << " -> " << p << std::endl;
            seen.insert(p);
        }

        for (int i = 0; i < buttons.size(); i++) {
            int n = process_button(buttons[i], 0);
            // std::cout << "0 -> " << buttons[i] << " -> " << n << std::endl;
            for (int j = 0; j < buttons.size(); j++) {
                int p = process_button(buttons[j], n);
                // std::cout << n << " -> " << buttons[j] << " -> " << p << std::endl;
                seen.insert(p);
            }
        }

        for (int i = 0; i < buttons.size(); i++)
        {
            int n = process_button(buttons[i], 0);
            // std::cout << "0 -> " << buttons[i] << " -> " << n << std::endl;
            for (int j = 0; j < buttons.size(); j++)
            {
                int p = process_button(buttons[j], n);
                // std::cout << n << " -> " << buttons[j] << " -> " << p << std::endl;
                for (int k = 0; k < buttons.size(); k++)
                {
                    int r = process_button(buttons[k], p);
                    // std::cout << p << " -> " << buttons[k] << " -> " << r << std::endl;
                    seen.insert(r);
                }
            }
        }

        return std::accumulate(seen.begin(), seen.end(), 0);
    }

    int part_2(std::string_view path) {
        std::string input = file::readFileAsString(path);

        std::vector<std::string> buttons = utils::splitString(input, " ");

        struct state
        {
            int nr = 0;
            std::string button;

            auto operator<=>(const state&) const = default;
        };

        std::vector<state> states;
        std::set<state> past;
        std::set<int> seen;
        for (int i = 0; i < buttons.size(); i++)
        {
            states.emplace_back(0, buttons[i]);
        }

        while (!states.empty())
        {
            std::vector<state> new_state;
            for (int i = 0; i < states.size(); i++)
            {
                if (past.contains(states[i])) {
                    continue;
                }
                past.insert(states[i]);
                seen.insert(states[i].nr);
                int k = process_button(states[i].button, states[i].nr);
                if (k >= 10000)
                {
                    continue;
                }
                for (int j = 0; j < buttons.size(); j++)
                {
                    if (!past.contains({k, buttons[j]})) {
                        new_state.emplace_back(k, buttons[j]);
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
