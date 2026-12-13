/*
 * Advent of Code 2026 - Day 4: Perilous Pier
 * Language: C++ (C++17)
 *
 * Build: g++ -O2 -std=c++17 -Wall -Wextra -o day4 day4.cpp
 * Run:   ./day4 input.txt      (or: ./day4 < input.txt)
 *
 * A barcode is a string over {r,o,y,g,b,v,?}.  A printer program of length p
 * prints position i from instruction (i mod p), so p works iff every residue
 * class modulo p contains at most one distinct KNOWN colour ('?' fits any).
 *
 * Equivalent formulation used here: p fails iff two known positions i<j of
 * different colours satisfy j == i (mod p), i.e. iff p divides the distance
 * d = j-i.  So:
 *   1. mark every distance d that occurs between two differently-coloured
 *      known positions ("bad" distances),
 *   2. the answer is the smallest p >= 1 dividing no bad distance.
 * p = n always works (each residue class then holds a single position), and
 * '?' positions never rule a p out.
 *
 * Part 1: sum of the minima over each line (each line is one barcode).
 * Part 2: the same computation on all lines concatenated (one barcode).
 *
 * Complexity: O(m^2 + n log n) where m = number of known-colour positions;
 *             for the ~20,000-long Part 2 barcode this is a few milliseconds.
 */
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

static bool is_valid(char c) {
    return std::string("roygbv?").find(c) != std::string::npos;
}

// smallest printer-program length that can print barcode s
static long long min_program(const std::string &s) {
    const std::size_t n = s.size();
    if (n == 0) return 0;

    std::vector<char> bad(n, 0);               // bad[d]: conflict at distance d
    std::vector<std::size_t> pos;
    std::vector<char> col;
    for (std::size_t i = 0; i < n; i++)
        if (s[i] != '?') { pos.push_back(i); col.push_back(s[i]); }

    const std::size_t m = pos.size();
    for (std::size_t i = 0; i < m; i++)
        for (std::size_t j = i + 1; j < m; j++)
            if (col[i] != col[j]) bad[pos[j] - pos[i]] = 1;

    for (std::size_t p = 1; p <= n; p++) {
        bool ok = true;
        for (std::size_t d = p; d < n; d += p)
            if (bad[d]) { ok = false; break; }
        if (ok) return (long long)p;
    }
    return (long long)n;                        // unreachable: p == n always works
}

int main(int argc, char **argv) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    if (argc > 1) {
        if (!std::freopen(argv[1], "r", stdin)) { std::perror("open"); return 1; }
    }

    std::vector<std::string> lines;
    std::string all, line;
    while (std::getline(std::cin, line)) {
        std::string clean;
        for (char c : line) if (is_valid(c)) clean.push_back(c);
        if (clean.empty()) continue;
        lines.push_back(clean);
        all += clean;                            // concatenation for Part 2
    }
    if (lines.empty()) { std::cerr << "error: empty input\n"; return 1; }

    long long part1 = 0;
    for (const auto &bc : lines) part1 += min_program(bc);
    const long long part2 = min_program(all);

    std::cout << "Part 1: " << part1 << "\n";
    std::cout << "Part 2: " << part2 << "\n";
    return 0;
}
