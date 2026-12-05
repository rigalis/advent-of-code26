/*
 * Advent of Code 2026 - Day 1: Dusty Shed
 * Language: C++ (C++17)
 *
 * Build: g++ -O2 -std=c++17 -Wall -Wextra -o day1 day1.cpp
 * Run:   ./day1 input.txt      (or: ./day1 < input.txt)
 *
 * Approach:
 *   1) Count frequencies with unordered_map.
 *   2) Build (count, id) pairs and sort ascending (ties broken by id).
 *   3) Part 1 = product of 3 IDs with largest counts (end of vector).
 *      Part 2 = product of 3 IDs with smallest counts (start of vector).
 *
 * Complexity: O(n + k log k) time, O(k) extra space (k = distinct IDs).
 */
#include <algorithm>
#include <cstdio>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

int main(int argc, char **argv) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    if (argc > 1) {
        if (!std::freopen(argv[1], "r", stdin)) { std::perror("open"); return 1; }
    }

    std::unordered_map<long long, long long> freq;
    long long id;
    while (std::cin >> id) freq[id]++;

    if (freq.size() < 3) { std::cerr << "error: need at least 3 distinct IDs\n"; return 1; }

    // store as {count, id} so the default sort orders by count then id
    std::vector<std::pair<long long, long long>> ents;
    ents.reserve(freq.size());
    for (const auto &kv : freq) ents.emplace_back(kv.second, kv.first);

    std::sort(ents.begin(), ents.end());  // ascending by (count, id)

    long long part1 = 1, part2 = 1;
    const size_t m = ents.size();
    for (size_t i = 0; i < 3; i++)     part2 *= ents[i].second;   // least common
    for (size_t i = m - 3; i < m; i++) part1 *= ents[i].second;   // most common

    std::cout << "Part 1: " << part1 << "\n";
    std::cout << "Part 2: " << part2 << "\n";
    return 0;
}
