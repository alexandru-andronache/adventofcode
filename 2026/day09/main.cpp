#include "file.h"
#include "utilities.h"
#include <array>
#include <vector>

#include <fmt/printf.h>

#ifdef TESTING
#include <gtest/gtest.h>
#endif

namespace aoc2026_day09 {
    int value(char c) {
        if (c == '|') return 2;
        if (c == '-') return 3;
        if (c == 'F') return 5;
        if (c == '7') return 7;
        if (c == 'L') return 11;
        if (c == 'J') return 13;
        return 0;
    }

    bool possible(int i, int j, std::string_view connect, const std::vector<std::string>& lines) {
        if (i < 0 || j < 0 || i >= lines.size() || j >= lines[i].size()) return false;
        return lines[i][j] == '.' || connect.find(lines[i][j]) != std::string_view::npos;
    }

    bool definite(int i, int j, std::string_view connect, const std::vector<std::string>& lines) {
        if (i < 0 || j < 0 || i >= lines.size() || j >= lines[i].size()) return false;
        return connect.find(lines[i][j]) != std::string_view::npos;
    }

    unsigned long long part_1(std::string_view path) {
        std::vector<std::string> lines = file::readFileAsArrayString(path);
        std::string_view fromUp = "|F7", fromDown = "|LJ", fromLeft = "-FL", fromRight = "-7J";
        unsigned long long result = 0;

        bool found = false;
        while (!found) {
            found = true;
            for (int i = 0; i < lines.size(); i++) {
                for (int j = 0; j < lines[i].size(); j++) {
                    if (lines[i][j] != '.') continue;

                    const bool pu = possible(i - 1, j, fromUp, lines), pd = possible(i + 1, j, fromDown, lines);
                    const bool pl = possible(i, j - 1, fromLeft, lines), pr = possible(i, j + 1, fromRight, lines);
                    const bool du = definite(i - 1, j, fromUp, lines), dd = definite(i + 1, j, fromDown, lines);
                    const bool dl = definite(i, j - 1, fromLeft, lines), dr = definite(i, j + 1, fromRight, lines);

                    bool up, down, left, right;
                    if (pu + pd + pl + pr == 2) {
                        up = pu; down = pd; left = pl; right = pr;
                    }
                    else if (du + dd + dl + dr == 2) {
                        up = du; down = dd; left = dl; right = dr;
                    }
                    else {
                        continue;
                    }

                    if (up && down) lines[i][j] = '|';
                    else if (left && right) lines[i][j] = '-';
                    else if (up && left) lines[i][j] = 'J';
                    else if (up && right) lines[i][j] = 'L';
                    else if (down && left) lines[i][j] = '7';
                    else lines[i][j] = 'F';
                    found = false;
                }
            }
        }

        for (int i = 0; i < lines.size(); i++) {
            for (int j = 0; j < lines[i].size(); j++) {
                result += value(lines[i][j]) * (1 + i + j * 1000);
            }
        }

        return result;
    }

    unsigned long long part_2(std::string_view path) {
        const std::vector<std::string> lines = file::readFileAsArrayString(path);

        std::vector<int> di = {-1, 1, 0, 0};
        std::vector<int> dj = {0, 0, -1, 1};
        std::vector<int> opposite = {1, 0, 3, 2};
        std::vector<std::string> shapes = {"|LJ", "|F7", "-7J", "-FL"};
        std::vector<std::string> connects = {"|JL", "|F7", "-7J", "-FL"};

        auto inside = [&](int i, int j) { return i >= 0 && j >= 0 && i < lines.size() && j < lines[0].size() && lines[i][j] != '#'; };

        std::vector edge(lines.size(), std::vector(lines[0].size(), std::array<int, 4>{-1, -1, -1, -1}));
        auto set = [&](int i, int j, int d, int v) {
            edge[i][j][d] = v;
            const int ni = i + di[d], nj = j + dj[d];
            if (inside(ni, nj)) edge[ni][nj][opposite[d]] = v;
        };

        for (int i = 0; i < lines.size(); i++) {
            for (int j = 0; j < lines[0].size(); j++) {
                if (!inside(i, j)) continue;
                const char c = lines[i][j];
                const bool known = c != '.';
                for (int d = 0; d < 4; d++) {
                    if (!inside(i + di[d], j + dj[d])) {
                        set(i, j, d, 0);
                    }
                    else if (known) {
                        set(i, j, d, connects[d].find(c) != std::string::npos ? 1 : 0);
                    }
                }
            }
        }

        std::vector<int> parent(lines.size() * lines[0].size());
        auto find = [&](int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        bool changed = true;
        while (changed) {
            changed = false;
            for (int i = 0; i < lines.size(); i++) {
                for (int j = 0; j < lines[0].size(); j++) {
                    if (!inside(i, j)) continue;
                    int on = 0, unknown = 0;
                    for (int d = 0; d < 4; d++) {
                        on += edge[i][j][d] == 1;
                        unknown += edge[i][j][d] == -1;
                    }
                    if (unknown == 0) continue;
                    if (on == 2) {
                        for (int d = 0; d < 4; d++) if (edge[i][j][d] == -1) set(i, j, d, 0);
                        changed = true;
                    }
                    else if (on + unknown == 2) {
                        for (int d = 0; d < 4; d++) if (edge[i][j][d] == -1) set(i, j, d, 1);
                        changed = true;
                    }
                }
            }

            for (int i = 0; i < lines.size() * lines[0].size(); i++) parent[i] = i;
            for (int i = 0; i < lines.size(); i++) {
                for (int j = 0; j < lines[0].size(); j++) {
                    for (int d : {1, 3}) {
                        if (inside(i, j) && edge[i][j][d] == 1) {
                            parent[find(i * lines[0].size() + j)] = find((i + di[d]) * lines[0].size() + j + dj[d]);
                        }
                    }
                }
            }
            for (int i = 0; i < lines.size(); i++) {
                for (int j = 0; j < lines[0].size(); j++) {
                    for (int d : {1, 3}) {
                        if (inside(i, j) && edge[i][j][d] == -1 && find(i * lines[0].size() + j) == find((i + di[d]) * lines[0].size() + j + dj[d])) {
                            set(i, j, d, 0);
                            changed = true;
                        }
                    }
                }
            }
        }

        unsigned long long result = 0;
        for (int i = 0; i < lines.size(); i++) {
            for (int j = 0; j < lines[0].size(); j++) {
                if (!inside(i, j)) continue;
                const auto& e = edge[i][j];
                char c = '.';
                if (e[0] && e[1]) c = '|';
                else if (e[2] && e[3]) c = '-';
                else if (e[1] && e[3]) c = 'F';
                else if (e[1] && e[2]) c = '7';
                else if (e[0] && e[3]) c = 'L';
                else if (e[0] && e[2]) c = 'J';
                result += value(c) * (1 + i + j * 1000);
            }
        }

        return result;
    }
}

#ifdef TESTING
    TEST(Test2026Day09, part_1_test) {
        ASSERT_EQ(aoc2026_day09::part_1("../2026/day09/input_test.in"), 1853455);
    }

    TEST(Test2026Day09, part_1_real_test) {
        ASSERT_EQ(aoc2026_day09::part_1("../2026/day09/input.in"), 8072985006);
    }

    TEST(Test2026Day09, part_2_test) {
        ASSERT_EQ(aoc2026_day09::part_2("../2026/day09/input_test.in"), 2663193);
    }

    TEST(Test2026Day09, part_2_real_test) {
        ASSERT_EQ(aoc2026_day09::part_2("../2026/day09/input.in"), 8701547557);
    }
#endif

#ifndef TESTING
int main() {
    fmt::print("Part 1: {}\n", aoc2026_day09::part_1("../2026/day09/input.in"));
    fmt::print("Part 2: {}\n", aoc2026_day09::part_2("../2026/day09/input.in"));

    return 0;
}
#endif
