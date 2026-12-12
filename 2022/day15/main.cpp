#include "file.h"
#include "utilities.h"
#include <ranges.h>
#include <iostream>
#include <vector>
#include <numeric>
#include <set>

namespace aoc2022_day15 {
    struct data {
        utils::point sensor;
        utils::point beacon;
        int dist;
    };

    std::vector<data> readData(std::string_view path) {
        std::vector<std::string> input = file::readFileAsArrayString(path);
        std::vector<data> points;
        for (const auto& l : input) {
            std::vector<std::string> t = utils::splitString(l, " =,:");
            points.push_back({{std::stoi(t[5]), std::stoi(t[3])},
                              {std::stoi(t[13]), std::stoi(t[11])}});
        }
        return points;
    }

    // positions on the row that are covered by at least one sensor
    aoc::Ranges<int> coverage(const std::vector<data>& points, int row) {
        aoc::Ranges<int> ranges;
        for (const auto& point : points) {
            int dist = utils::manhattanDistance(point.beacon.x, point.beacon.y, point.sensor.x, point.sensor.y);
            int dist_x = dist - std::abs(point.sensor.x - row);
            ranges.addRange(point.sensor.y - dist_x, point.sensor.y + dist_x);
        }
        return ranges;
    }

    int part_1(std::string_view path, int row) {
        std::vector<data> points = readData(path);
        aoc::Ranges<int> ranges = coverage(points, row);

        std::set<int> unique;
        for (const auto& p : points) {
            if (p.sensor.x == row) {
                unique.insert(p.sensor.y);
            }
            if (p.beacon.x == row) {
                unique.insert(p.beacon.y);
            }
        }

        return ranges.count() - unique.size();
    }

    unsigned long long part_2(std::string_view path, int size) {
        std::vector<data> points = readData(path);

        for (int row = 0; row <= size; ++row) {
            aoc::Ranges<int> uncovered = coverage(points, row).complement(0, size);
            if (!uncovered.empty()) {
                return uncovered.min() * 4000000ULL + row;
            }
        }
        return 0;
    }
}

#ifndef TESTING
int main() {
    std::cout << "Part 1: " << aoc2022_day15::part_1("../2022/day15/input.in", 2000000) << std::endl;
    std::cout << "Part 1: " << aoc2022_day15::part_2("../2022/day15/input.in", 4000000) << std::endl;

    return 0;
}
#endif
