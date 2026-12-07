#include "file.h"
#include "utilities.h"
#include <vector>
#include "z3++.h"
#include <cmath>
#include <map>
#include <iostream>

#include <fmt/printf.h>

#ifdef TESTING
#include <gtest/gtest.h>
#endif

namespace aoc2026_day07 {

    std::string solve(std::string_view path, const std::string& node) {
        std::vector<std::string> lines = file::readFileAsArrayString(path);

        z3::config cfg;
        z3::context context(cfg);
        z3::solver solver(context);

        std::map<std::string, std::pair<z3::expr, z3::expr>> lights;
        auto light = [&](const std::string& name) {
            return lights.try_emplace(name,
                context.real_const(("x_" + name).c_str()),
                context.real_const(("y_" + name).c_str())).first->second;
        };

        for (const auto& line : lines)
        {
            std::vector<std::string> tokens = utils::splitString(line, " ,");
            auto a = light(tokens[0]);
            if (tokens[2] == "at") {
                solver.add(a.first == std::stoi(tokens[3]));
                solver.add(a.second == std::stoi(tokens[4]));
            }
            else if (tokens[4] == "from") {
                auto b = light(tokens[5]);
                solver.add(a.first == b.first + std::stoi(tokens[2]));
                solver.add(a.second == b.second + std::stoi(tokens[3]));
            }
            else {
                auto b = light(tokens[3]);
                auto c = light(tokens[5]);
                solver.add(2 * a.first == b.first + c.first);
                solver.add(2 * a.second == b.second + c.second);
            }
        }

        solver.check();

        auto value = light(node);
        int xValue = solver.get_model().eval(value.first).get_numeral_int();
        int yValue = solver.get_model().eval(value.second).get_numeral_int();

        solver.add(value.first != xValue || value.second != yValue);
        solver.check();

        return std::to_string(xValue) + "," + std::to_string(yValue);
    }

    std::string part_1(std::string_view path) {
        return solve(path, "SHOVEL");
    }


    std::string part_2(std::string_view path) {
        return solve(path, "X");
    }
}

#ifdef TESTING
    TEST(Test2026Day07, part_1_test) {
        ASSERT_EQ(aoc2026_day07::part_1("../2026/day07/input_test.in"), "10185,13797");
    }

    TEST(Test2026Day07, part_1_real_test) {
        ASSERT_EQ(aoc2026_day07::part_1("../2026/day07/input.in"), "19959,11185");
    }

    // TEST(Test2026Day07, part_2_test) {
    //     ASSERT_EQ(aoc2026_day07::part_2("../2026/day07/input_test.in"), 0);
    // }

    TEST(Test2026Day07, part_2_real_test) {
        ASSERT_EQ(aoc2026_day07::part_2("../2026/day07/input.in"), "17537,13787");
    }
#endif

#ifndef TESTING
int main() {
    fmt::print("Part 1: {}\n", aoc2026_day07::part_1("../2026/day07/input.in"));
    fmt::print("Part 2: {}\n", aoc2026_day07::part_2("../2026/day07/input.in"));

    return 0;
}
#endif
