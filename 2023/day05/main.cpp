#include "file.h"
#include "utilities.h"
#include <ranges.h>
#include <iostream>
#include <vector>

#ifdef TESTING
#include <gtest/gtest.h>
#endif

namespace aoc2023_day05 {
    unsigned long long part_1(std::string_view path) {
        std::vector<std::string> input = file::readFileAsArrayString(path);
        std::vector<std::string> seed = utils::splitString(input[0], " ");
        std::vector<unsigned long long> seeds;
        for (int i = 1; i < seed.size(); ++i) {
            seeds.push_back(std::stoull(seed[i]));
        }
        int index = 3;
        while (index < input.size()) {
            std::vector<std::pair<unsigned long long, unsigned long long>> pairs1;
            std::vector<std::pair<unsigned long long, unsigned long long>> pairs2;
            while (index < input.size()  && !input[index].empty()) {
                std::vector<std::string> t = utils::splitString(input[index], " ");
                pairs2.emplace_back(std::stoull(t[0]), std::stoull(t[0]) + std::stoull(t[2]) - 1);
                pairs1.emplace_back(std::stoull(t[1]), std::stoull(t[1]) + std::stoull(t[2]) - 1);
                index++;
            }
            for (auto& s : seeds) {
                for (int j = 0; j < pairs1.size(); ++j) {
                    if (s >= pairs1[j].first && s <= pairs1[j].second) {
                        s += pairs2[j].first - pairs1[j].first;
                        break;
                    }
                }
            }
            index += 2;
        }

        return *std::min_element(seeds.begin(), seeds.end());
    }

    unsigned long long part_2(std::string_view path) {
        std::vector<std::string> input = file::readFileAsArrayString(path);
        std::vector<std::string> seed = utils::splitString(input[0], " ");
        aoc::Ranges<unsigned long long> seeds;
        for (int i = 1; i < seed.size(); i += 2) {
            seeds.addRange(std::stoull(seed[i]), std::stoull(seed[i]) + std::stoull(seed[i + 1]) - 1);
        }
        int index = 3;
        while (index < input.size()) {
            aoc::Ranges<unsigned long long> mapped;
            while (index < input.size() && !input[index].empty()) {
                std::vector<std::string> t = utils::splitString(input[index], " ");
                const unsigned long long destination = std::stoull(t[0]);
                const unsigned long long source = std::stoull(t[1]);
                const unsigned long long length = std::stoull(t[2]);

                // the part of the seeds inside the source range is moved, the rest is left for the next lines
                const auto moved = seeds.intersect(source, source + length - 1);
                for (const auto& r : moved.ranges()) {
                    mapped.addRange(r.first - source + destination, r.second - source + destination);
                }
                seeds.removeRange(source, source + length - 1);
                index++;
            }
            // seeds not covered by any line keep their value
            mapped.add(seeds);
            seeds = mapped;
            index += 2;
        }

        return seeds.min();
    }
}

#ifdef TESTING
TEST(Tests2023Day05, part_1_test) {
    ASSERT_EQ(aoc2023_day05::part_1("../2023/day05/input_test.in"), 35);
}

TEST(Tests2023Day05, part_1_real_test) {
    ASSERT_EQ(aoc2023_day05::part_1("../2023/day05/input.in"), 157211394);
}

TEST(Tests2023Day05, part_2_test) {
    ASSERT_EQ(aoc2023_day05::part_2("../2023/day05/input_test.in"), 46);
}

TEST(Tests2023Day05, part_2_real_test) {
    ASSERT_EQ(aoc2023_day05::part_2("../2023/day05/input.in"), 50855035);
}
#endif

#ifndef TESTING
int main() {
    std::cout << "Part 1: " << aoc2023_day05::part_1("../2023/day05/input.in") << std::endl;
    std::cout << "Part 2: " << aoc2023_day05::part_2("../2023/day05/input.in") << std::endl;

    return 0;
}
#endif
