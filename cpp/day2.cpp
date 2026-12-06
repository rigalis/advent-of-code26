/*
 * Advent of Code 2026 - Day 2: Fulminating Farmland
 * Language: C++ (C++17)
 *
 * Build: g++ -O2 -std=c++17 -Wall -Wextra -o day2 day2.cpp
 * Run:   ./day2 input.txt      (or: ./day2 < input.txt)
 *
 * Waypoints repeat: r o y g b v (indices 0..5).
 * Distance from color a to the next waypoint of color b:
 *     index(b) > index(a) ? index(b) - index(a) : 6 - index(a) + index(b)
 *     (so a == b costs a full cycle = 6)
 *
 * Part 1: start at red, sum distances following the program in order.
 * Part 2: reorder the same multiset of colors greedily, always playing the
 *         instruction that moves furthest from the current position.
 *
 * Complexity: O(n) time, O(1) space.
 */
#include <array>
#include <cstdio>
#include <iostream>

static int idx(char c) {
    switch (c) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
    }
    return -1;
}

static int dist_idx(int a, int b) {
    return (b > a) ? (b - a) : (6 - a + b);   // a == b -> 6
}

int main(int argc, char **argv) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    if (argc > 1) {
        if (!std::freopen(argv[1], "r", stdin)) { std::perror("open"); return 1; }
    }

    long long part1 = 0, n = 0;
    std::array<int, 6> counts{};
    int cur = 0;                 // start at red

    char c;
    while (std::cin.get(c)) {
        int j = idx(c);
        if (j < 0) continue;     // skip whitespace / newlines
        part1 += dist_idx(cur, j);
        cur = j;
        counts[j]++;
        n++;
    }

    if (n < 1) { std::cerr << "error: empty program\n"; return 1; }

    // Part 2: greedy reorder to maximise distance
    long long part2 = 0, rem = n;
    int cur2 = 0;
    while (rem > 0) {
        int best = -1, bestd = -1;
        for (int j = 0; j < 6; j++) {
            if (counts[j] > 0) {
                int d = dist_idx(cur2, j);
                if (d > bestd) { bestd = d; best = j; }
            }
        }
        part2 += bestd;
        counts[best]--;
        rem--;
        cur2 = best;
    }

    std::cout << "Part 1: " << part1 << "\n";
    std::cout << "Part 2: " << part2 << "\n";
    return 0;
}
