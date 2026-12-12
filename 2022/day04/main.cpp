#include "file.h"
#include "utilities.h"
#include <ranges.h>
#include <iostream>
#include <vector>
#include <algorithm>

namespace aoc2022_day04 {
    int part_1(std::string_view path) {
        int sol = 0;
        std::vector<std::string> input = file::readFileAsArrayString(path);
        for (const auto& line : input) {
            std::vector<int> tokens = utils::splitStringToInt(line, " -,");
            const aoc::Ranges<int> first{{tokens[0], tokens[1]}};
            const aoc::Ranges<int> second{{tokens[2], tokens[3]}};
            if (first.contains(tokens[2], tokens[3]) || second.contains(tokens[0], tokens[1])) {
                sol++;
            }
        }
        return sol;
    }

    int part_2(std::string_view path) {
        int sol = 0;
        std::vector<std::string> input = file::readFileAsArrayString(path);
        for (const auto& line : input) {
            std::vector<int> tokens = utils::splitStringToInt(line, " -,");
            if (aoc::Ranges<int>{{tokens[0], tokens[1]}}.overlaps(tokens[2], tokens[3])) {
                sol++;
            }
        }
        return sol;
    }
}

#ifndef TESTING
int main() {
    std::cout << "Part 1: " << aoc2022_day04::part_1("../2022/day04/input.in") << std::endl;
    std::cout << "Part 2: " << aoc2022_day04::part_2("../2022/day04/input.in") << std::endl;

    return 0;
}
#endif
