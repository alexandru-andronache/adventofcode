#include "file.h"
#include "utilities.h"
#include <array>
#include <iostream>
#include <map>
#include <ostream>
#include <queue>
#include <set>
#include <string>
#include <vector>

#include <fmt/printf.h>

#ifdef TESTING
#include <gtest/gtest.h>
#endif

namespace aoc2026_day12 {
    using ull = unsigned long long;
    constexpr ull INF = std::numeric_limits<ull>::max();
    constexpr int OPPOSITE[4] = {1, 0, 3, 2};
    using Matrix = std::array<std::array<ull, 4>, 4>;

    struct room {
        std::vector<std::string> names;
        std::vector<std::string> mundane;
    };

    std::map<char, room> parseInput(std::string_view path) {
        std::vector<std::string> lines = file::readFileAsArrayString(path);
        std::map<char, room> rooms;
        int i = 0;
        while (i < lines.size()) {
            if (!lines[i].starts_with("Room")) {
                ++i;
                continue;
            }
            char name = lines[i][6];
            ++i;
            std::vector<std::string> grids[2];
            for (auto& grid : grids) {
                while (i < lines.size() && lines[i].empty()) ++i;
                while (i < lines.size() && !lines[i].empty()) grid.push_back(lines[i++]);
            }
            rooms[name] = {grids[0], grids[1]};
        }
        return rooms;
    }

    std::array<std::pair<int, int>, 4> doors(const std::vector<std::string>& m) {
        int n = m.size(), w = m[0].size();
        std::array<std::pair<int, int>, 4> d{};
        d[0] = {0, m[0].find('.')};
        d[1] = {n - 1, m[n - 1].find('.')};
        for (int i = 0; i < n; ++i) {
            if (m[i][0] == '.') d[2] = {i, 0};
            if (m[i][w - 1] == '.') d[3] = {i, w - 1};
        }
        return d;
    }

    Matrix mundane_distances(const std::vector<std::string>& m) {
        int n = m.size(), w = m[0].size();
        auto d = doors(m);
        Matrix res;
        for (int a = 0; a < 4; ++a) {
            std::vector<std::vector<ull>> dist(n, std::vector<ull>(w, INF));
            std::queue<std::pair<int, int>> q;
            dist[d[a].first][d[a].second] = 0;
            q.push(d[a]);
            while (!q.empty()) {
                auto [i, j] = q.front();
                q.pop();
                for (auto [di, dj] : {std::pair{1, 0}, {-1, 0}, {0, 1}, {0, -1}}) {
                    int ni = i + di, nj = j + dj;
                    if (ni < 0 || nj < 0 || ni >= n || nj >= w || m[ni][nj] != '.' || dist[ni][nj] != INF) continue;
                    dist[ni][nj] = dist[i][j] + 1;
                    q.push({ni, nj});
                }
            }
            for (int b = 0; b < 4; ++b) res[a][b] = dist[d[b].first][d[b].second];
        }
        return res;
    }

    Matrix expand(const room& room, const std::map<char, Matrix>& dist) {
        int n = room.names.size();
        auto on_side = [&](int s, int i, int j) {
            return (s == 0 && i == 0) || (s == 1 && i == n - 1) || (s == 2 && j == 0) || (s == 3 && j == n - 1);
        };
        constexpr int DI[4] = {-1, 1, 0, 0};
        constexpr int DJ[4] = {0, 0, -1, 1};
        Matrix res;
        for (int a = 0; a < 4; ++a) {
            std::vector<ull> best(n * n * 4, INF);
            using State = std::pair<ull, int>;
            std::priority_queue<State, std::vector<State>, std::greater<>> pq;
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    if (on_side(a, i, j)) {
                        best[(i * n + j) * 4 + a] = 0;
                        pq.push({0, (i * n + j) * 4 + a});
                    }
            while (!pq.empty()) {
                auto [c, id] = pq.top();
                pq.pop();
                if (c > best[id]) continue;
                int s = id % 4, j = (id / 4) % n, i = (id / 4) / n;
                const Matrix& m = dist.at(room.names[i][j]);
                for (int b = 0; b < 4; ++b) {
                    if (m[s][b] >= INF) continue;
                    int nid = (i * n + j) * 4 + b;
                    if (c + m[s][b] < best[nid]) {
                        best[nid] = c + m[s][b];
                        pq.push({best[nid], nid});
                    }
                }
                int ni = i + DI[s], nj = j + DJ[s];
                if (ni < 0 || nj < 0 || ni >= n || nj >= n) continue;
                int nid = (ni * n + nj) * 4 + OPPOSITE[s];
                if (c + 1 < best[nid]) {
                    best[nid] = c + 1;
                    pq.push({c + 1, nid});
                }
            }
            for (int b = 0; b < 4; ++b) {
                res[a][b] = INF;
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j)
                        if (on_side(b, i, j)) res[a][b] = std::min(res[a][b], best[(i * n + j) * 4 + b]);
            }
        }
        return res;
    }

    ull part_1(std::string_view path, int expansions = 8) {
        auto rooms = parseInput(path);
        std::map<char, Matrix> dist;
        for (const auto& [name, room] : rooms) dist[name] = mundane_distances(room.mundane);
        for (int e = 0; e < expansions; ++e) {
            std::map<char, Matrix> next;
            for (const auto& [name, room] : rooms) next[name] = expand(room, dist);
            dist = std::move(next);
        }
        return expand(rooms.at('T'), dist)[2][3];
    }
}

#ifdef TESTING
    TEST(Test2026Day12, part_1_test) {
        ASSERT_EQ(aoc2026_day12::part_1("../2026/day12/input_test.in", 0), 40);
        ASSERT_EQ(aoc2026_day12::part_1("../2026/day12/input_test.in"), 19472200);
    }

    TEST(Test2026Day12, part_1_real_test) {
        ASSERT_EQ(aoc2026_day12::part_1("../2026/day12/input.in"), 880280834374996);
    }
#endif

#ifndef TESTING
int main() {
    fmt::print("Part 1: {}\n", aoc2026_day12::part_1("../2026/day12/input.in"));

    return 0;
}
#endif
