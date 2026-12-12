#include "file.h"
#include "utilities.h"
#include <ranges.h>
#include <iostream>
#include <cmath>
#include <optional>

namespace aoc2016_day20 {
    aoc::Ranges<long long> readBlocked(std::string_view path) {
        std::vector<std::string> input = file::readFileAsArrayString(path);
        aoc::Ranges<long long> blocked;
        for (const auto& line : input) {
            std::vector<std::string> s = utils::splitString(line, "-");
            blocked.addRange(std::stoll(s[0]), std::stoll(s[1]));
        }
        return blocked;
    }

    long long part_1(std::string_view path) {
        return readBlocked(path).complement(0, 4294967295).min();
    }

    long long part_2(std::string_view path, long long start = 0, long long finish = 4294967295) {
        return readBlocked(path).complement(start, finish).count();
    }

}


#ifndef TESTING
int main() {
    std::cout << "Part 1: " << aoc2016_day20::part_1("../2016/day20/input.in") << std::endl;
    std::cout << "Part 2: " << aoc2016_day20::part_2("../2016/day20/input.in") << std::endl;

    return 0;
}
#endif
