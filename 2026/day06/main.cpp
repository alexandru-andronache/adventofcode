#include "file.h"
#include "utilities.h"
#include <cmath>
#include <map>
#include <queue>
#include <set>
#include <vector>

#include <fmt/printf.h>

#ifdef TESTING
#include <gtest/gtest.h>
#endif

namespace aoc2026_day06 {
    int part_1(std::string_view path) {
        std::vector<std::string> lines = file::readFileAsArrayString(path);
        std::map<int, std::set<int>> connections;

        for (const auto& line : lines) {
            std::vector<int> tokens = utils::splitStringToInt(line, "-,");
            for (int i = 1; i < tokens.size(); ++i) {
                connections[tokens[0]].insert(tokens[i]);
                connections[tokens[i]].insert(tokens[0]);
            }
        }

        while (connections.size() > 1) {
            std::vector<int> outer;
            for (const auto& [id, neighbours] : connections) {
                if (neighbours.size() < 4) {
                    outer.push_back(id);
                }
            }
            for (int id : outer) {
                connections.erase(id);
            }
            for (auto& [id, neighbours] : connections) {
                for (int removed : outer) {
                    neighbours.erase(removed);
                }
            }
        }

        return connections.begin()->first;
    }

    std::map<int, int> bfs(const std::map<int, std::set<int>>& connections, int start) {
        std::map<int, int> dist = {{start, 0}};
        std::queue<int> q;
        q.push(start);
        while (!q.empty()) {
            int cur = q.front();
            q.pop();
            for (int next : connections.at(cur)) {
                if (!dist.contains(next)) {
                    dist[next] = dist[cur] + 1;
                    q.push(next);
                }
            }
        }
        return dist;
    }

    std::string part_2(std::string_view path, std::map<int, std::pair<int, int>> coordinates, int point) {
        std::vector<std::string> lines = file::readFileAsArrayString(path);
        std::map<int, std::set<int>> connections;

        for (const auto& line : lines) {
            std::vector<int> tokens = utils::splitStringToInt(line, "-,");
            for (int i = 1; i < tokens.size(); ++i) {
                connections[tokens[0]].insert(tokens[i]);
                connections[tokens[i]].insert(tokens[0]);
            }
        }

        int side = std::sqrt(connections.size());

        std::vector<int> corners;
        for (const auto& [id, neighbours] : connections) {
            if (neighbours.size() == 2) {
                corners.push_back(id);
            }
        }

        const int origin = corners[0];
        const std::map<int, int> fromOrigin = bfs(connections, origin);
        int cornerX = -1, cornerY = -1;
        for (int c : corners) {
            if (fromOrigin.at(c) == side - 1) {
                (cornerX == -1 ? cornerX : cornerY) = c;
            }
        }
        std::map<int, int> fromX = bfs(connections, cornerX);

        std::map<int, std::pair<int, int>> position;
        for (const auto& [id, d] : fromOrigin) {
            int x = (d - fromX.at(id) + side - 1) / 2;
            position[id] = {x, d - x};
        }

        for (int swap = 0; swap < 2; ++swap) {
            for (int flipX = 0; flipX < 2; ++flipX) {
                for (int flipY = 0; flipY < 2; ++flipY) {
                    auto transform = [&](int id) {
                        auto [x, y] = position.at(id);
                        if (swap) std::swap(x, y);
                        if (flipX) x = side - 1 - x;
                        if (flipY) y = side - 1 - y;
                        return std::pair{x, y};
                    };

                    const auto first = coordinates.begin();
                    const auto [fx, fy] = transform(first->first);
                    const int offsetX = first->second.first - fx;
                    const int offsetY = first->second.second - fy;

                    bool matches = true;
                    for (const auto& [id, target] : coordinates) {
                        const auto [x, y] = transform(id);
                        matches &= (x + offsetX == target.first && y + offsetY == target.second);
                    }
                    if (matches) {
                        const auto [x, y] = transform(point);
                        return std::to_string(x + offsetX) + "," + std::to_string(y + offsetY);
                    }
                }
            }
        }

        return "";
    }
}

#ifdef TESTING
    TEST(Test2026Day06, part_1_test) {
        ASSERT_EQ(aoc2026_day06::part_1("../2026/day06/input_test.in"), 6);
    }

    TEST(Test2026Day06, part_1_real_test) {
        ASSERT_EQ(aoc2026_day06::part_1("../2026/day06/input.in"), 1125);
    }

    TEST(Test2026Day06, part_2_test) {
        ASSERT_EQ(aoc2026_day06::part_2("../2026/day06/input_test.in", {{1, {11, 20}}, {2, {10, 22}}, {3, {12, 20}}}, 7), "12,22");
    }

    TEST(Test2026Day06, part_2_real_test) {
        ASSERT_EQ(aoc2026_day06::part_2("../2026/day06/input.in", {{1, {47, 30}}, {2, {29, 59}}, {3, {56, 35}}}, 2026), "43,57");
    }
#endif

#ifndef TESTING
int main() {
    fmt::print("Part 1: {}\n", aoc2026_day06::part_1("../2026/day06/input.in"));
    fmt::print("Part 2: {}\n", aoc2026_day06::part_2("../2026/day06/input.in", {{1, {47, 30}}, {2, {29, 59}}, {3, {56, 35}}}, 2026));

    return 0;
}
#endif
