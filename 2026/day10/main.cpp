#include "file.h"
#include "utilities.h"
#include <algorithm>
#include <bit>
#include <numeric>
#include <queue>
#include <unordered_map>
#include <vector>

#include <fmt/printf.h>

#ifdef TESTING
#include <gtest/gtest.h>
#endif

namespace aoc2026_day10 {
    std::vector<std::vector<std::string>> readRegions(const std::vector<std::string>& lines) {
        std::vector<std::vector<std::string>> regions(1);
        for (const auto& line : lines) {
            if (line.empty()) {
                regions.emplace_back();
            }
            else {
                regions.back().push_back(line);
            }
        }
        return regions;
    }

    unsigned long long part_1(std::string_view path) {
        std::vector<std::string> lines = file::readFileAsArrayString(path);
        unsigned long long result = 1;

        const auto regions = readRegions(lines);

        for (const auto& grid : regions) {
            if (grid.empty()) continue;

            std::vector<std::pair<int, int>> robots, shelters;
            for (int i = 0; i < grid.size(); i++) {
                for (int j = 0; j < grid[0].size(); j++) {
                    if (grid[i][j] == '@') robots.emplace_back(i, j);
                    if (grid[i][j] == 'S') shelters.emplace_back(i, j);
                }
            }

            const int r = robots.size();
            const int s = shelters.size();
            const int inf = 1000000;
            std::vector cost(r, std::vector<int>(s, inf));
            for (int k = 0; k < r; k++) {
                std::vector dist(grid.size(), std::vector<int>(grid[0].size(), -1));
                std::queue<std::pair<int, int>> q;
                q.push(robots[k]);
                dist[robots[k].first][robots[k].second] = 0;
                while (!q.empty()) {
                    auto [i, j] = q.front();
                    q.pop();
                    for (auto [di, dj] : {std::pair{-1, 0}, {1, 0}, {0, -1}, {0, 1}}) {
                        const int ni = i + di, nj = j + dj;
                        if (ni < 0 || nj < 0 || ni >= grid.size() || nj >= grid[0].size() || grid[ni][nj] == '#' || dist[ni][nj] != -1) continue;
                        dist[ni][nj] = dist[i][j] + 1;
                        q.emplace(ni, nj);
                    }
                }
                for (int t = 0; t < s; t++) {
                    if (dist[shelters[t].first][shelters[t].second] != -1) {
                        cost[k][t] = dist[shelters[t].first][shelters[t].second];
                    }
                }
            }

            std::vector<int> best(1 << s, inf);
            best[0] = 0;
            for (int mask = 0; mask < (1 << s); mask++) {
                const int k = std::popcount(static_cast<unsigned>(mask));
                if (k >= r || best[mask] >= inf) continue;
                for (int t = 0; t < s; t++) {
                    if (mask & (1 << t)) continue;
                    best[mask | (1 << t)] = std::min(best[mask | (1 << t)], best[mask] + cost[k][t]);
                }
            }
            int total = inf;
            for (int mask = 0; mask < (1 << s); mask++) {
                if (std::popcount(static_cast<unsigned>(mask)) == r) total = std::min(total, best[mask]);
            }
            result *= total;
        }

        return result;
    }

    unsigned long long part_2(std::string_view path) {
        std::vector<std::string> lines = file::readFileAsArrayString(path);
        unsigned long long result = 1;

        for (const auto& grid : readRegions(lines)) {
            if (grid.empty()) continue;

            std::vector<int> start;
            for (int i = 0; i < grid.size(); i++) {
                for (int j = 0; j < grid[0].size(); j++) {
                    if (grid[i][j] == '@') start.push_back(i * grid[0].size() + j);
                }
            }

            int di[] = {-1, 1, 0, 0};
            int dj[] = {0, 0, -1, 1};

            std::vector<int> toShelter(grid.size() * grid[0].size(), -1);
            {
                std::queue<int> q;
                for (int i = 0; i < grid.size(); i++) {
                    for (int j = 0; j < grid[0].size(); j++) {
                        if (grid[i][j] == 'S') {
                            toShelter[i * grid[0].size() + j] = 0;
                            q.push(i * grid[0].size() + j);
                        }
                    }
                }
                while (!q.empty()) {
                    int p = q.front();
                    q.pop();
                    for (int d = 0; d < 4; d++) {
                        int ni = p / grid[0].size() + di[d], nj = p % grid[0].size() + dj[d];
                        if (ni < 0 || nj < 0 || ni >= grid.size() || nj >= grid[0].size() || grid[ni][nj] == '#' || toShelter[ni * grid[0].size() + nj] != -1) continue;
                        toShelter[ni * grid[0].size() + nj] = toShelter[p] + 1;
                        q.push(ni * grid[0].size() + nj);
                    }
                }
            }
            auto heuristic = [&](const std::vector<int>& v) {
                int h = 0;
                for (int p : v) h = std::max(h, toShelter[p]);
                return h;
            };
            auto encode = [](const std::vector<int>& v) {
                std::string key(v.size() * 2, ' ');
                for (size_t k = 0; k < v.size(); k++) {
                    key[2 * k] = static_cast<char>(v[k] & 0xFF);
                    key[2 * k + 1] = static_cast<char>(v[k] >> 8);
                }
                return key;
            };

            std::unordered_map<std::string, int> best{{encode(start), 0}};
            std::vector<std::vector<std::vector<int>>> buckets(heuristic(start) + 1);
            buckets.back().push_back(start);
            std::vector<char> occupied(grid.size() * grid[0].size(), 0);
            int answer = -1;
            for (size_t f = 0; answer == -1 && f < buckets.size(); f++) {
                for (size_t index = 0; index < buckets[f].size() && answer == -1; index++) {
                    const std::vector<int> state = buckets[f][index];
                    int g = best[encode(state)];
                    if (g + heuristic(state) != static_cast<int>(f)) continue;
                    if (std::ranges::all_of(state, [&](int p) { return grid[p / grid[0].size()][p % grid[0].size()] == 'S'; })) {
                        answer = g;
                        break;
                    }

                    for (int d = 0; d < 4; d++) {
                        std::vector<int> order(start.size());
                        std::iota(order.begin(), order.end(), 0);
                        std::ranges::sort(order, [&](int a, int b) {
                            return (state[a] / grid[0].size() * di[d] + state[a] % grid[0].size() * dj[d]) > (state[b] / grid[0].size() * di[d] + state[b] % grid[0].size() * dj[d]);
                        });

                        std::vector<int> next = state;
                        for (int p : state) occupied[p] = 1;
                        for (int k : order) {
                            const int ni = state[k] / grid[0].size() + di[d], nj = state[k] % grid[0].size() + dj[d];
                            if (ni < 0 || nj < 0 || ni >= grid.size() || nj >= grid[0].size() || grid[ni][nj] == '#') continue;
                            if (occupied[ni * grid[0].size() + nj]) continue;
                            occupied[state[k]] = 0;
                            occupied[ni * grid[0].size() + nj] = 1;
                            next[k] = ni * grid[0].size() + nj;
                        }
                        for (int p : next) occupied[p] = 0;

                        const auto [it, inserted] = best.try_emplace(encode(next), g + 1);
                        if (!inserted && it->second <= g + 1) continue;
                        it->second = g + 1;
                        const size_t nf = g + 1 + heuristic(next);
                        if (nf >= buckets.size()) buckets.resize(nf + 1);
                        buckets[nf].push_back(std::move(next));
                    }
                }
            }
            result *= answer;
        }

        return result;
    }
}

#ifdef TESTING
    TEST(Test2026Day10, part_1_test) {
        ASSERT_EQ(aoc2026_day10::part_1("../2026/day10/input_test.in"), 48384);
    }

    TEST(Test2026Day10, part_1_real_test) {
        ASSERT_EQ(aoc2026_day10::part_1("../2026/day10/input.in"), 31054233600);
    }

    TEST(Test2026Day10, part_2_test) {
        ASSERT_EQ(aoc2026_day10::part_2("../2026/day10/input_test.in"), 11424);
    }

    TEST(Test2026Day10, part_2_real_test) {
        ASSERT_EQ(aoc2026_day10::part_2("../2026/day10/input.in"), 783045120);
    }
#endif

#ifndef TESTING
int main() {
    fmt::print("Part 1: {}\n", aoc2026_day10::part_1("../2026/day10/input.in"));
    fmt::print("Part 2: {}\n", aoc2026_day10::part_2("../2026/day10/input.in"));

    return 0;
}
#endif
