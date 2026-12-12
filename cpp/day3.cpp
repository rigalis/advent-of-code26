/*
 * Advent of Code 2026 - Day 3: Foggy Forest
 * Language: C++ (C++17)
 *
 * Build: g++ -O2 -std=c++17 -Wall -Wextra -o day3 day3.cpp
 * Run:   ./day3 input.txt      (or: ./day3 < input.txt)
 *
 * Part 1: count grid-aligned squares whose four corners are trees (#).
 *         For side length s, the corners are (r,c), (r,c+s), (r+s,c),
 *         (r+s,c+s).
 *
 * Part 2: count squares at ANY rotation.  Describe a square by one corner
 *         P = (r, c) and a side vector v = (d1, d2) with d1 >= 1, d2 >= 0.
 *         Rotating v by 90 degrees gives w = (-d2, d1), and the four corners
 *         are P, P+v, P+v+w, P+w.  Restricting to d1 > 0, d2 >= 0 selects
 *         exactly one directed edge of every square (among v, w, -v, -w),
 *         so each square is counted exactly once.  d2 = 0 recovers the
 *         axis-aligned squares of Part 1.
 *
 * Bounds used below (all four corners inside the R x C grid):
 *     d1 <= R-1-r            (P+v row)
 *     d1 <= C-1-c            (P+w column)
 *     d2 <= r                (P+w row >= 0)
 *     d2 <= C-1-c-d1         (P+v+w column)
 */
#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char **argv) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    if (argc > 1) {
        if (!std::freopen(argv[1], "r", stdin)) { std::perror("open"); return 1; }
    }

    std::vector<std::string> grid;
    std::string line;
    while (std::getline(std::cin, line)) {
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ' ||
                                 line.back() == '\t'))
            line.pop_back();
        if (!line.empty()) grid.push_back(line);   // skip blank lines
    }
    if (grid.empty()) { std::cerr << "error: empty grid\n"; return 1; }

    const long R = (long)grid.size(), C = (long)grid[0].size();
    for (const auto &row : grid)
        if ((long)row.size() != C) { std::cerr << "error: ragged grid\n"; return 1; }

    auto tree = [&](long r, long c) {
        return r >= 0 && r < R && c >= 0 && c < C && grid[r][c] == '#';
    };

    /* -------- Part 1: axis-aligned squares -------- */
    long long part1 = 0;
    const long smax = std::min(R, C);
    for (long s = 1; s < smax; s++)
        for (long r = 0; r + s < R; r++)
            for (long c = 0; c + s < C; c++)
                if (tree(r, c) && tree(r, c + s) && tree(r + s, c) && tree(r + s, c + s))
                    part1++;

    /* -------- Part 2: squares at any rotation -------- */
    long long part2 = 0;
    for (long r = 0; r < R; r++) {
        for (long c = 0; c < C; c++) {
            if (!tree(r, c)) continue;
            const long d1max = std::min(R - 1 - r, C - 1 - c);
            for (long d1 = 1; d1 <= d1max; d1++) {
                const long d2max = std::min(r, C - 1 - c - d1);
                for (long d2 = 0; d2 <= d2max; d2++) {
                    if (tree(r + d1, c + d2) &&              // P+v
                        tree(r + d1 - d2, c + d1 + d2) &&    // P+v+w
                        tree(r - d2, c + d1))                // P+w
                        part2++;
                }
            }
        }
    }

    std::cout << "Part 1: " << part1 << "\n";
    std::cout << "Part 2: " << part2 << "\n";
    return 0;
}
