/*
 * Advent of Code 2026 - Day 2: Fulminating Farmland
 * Language: C (C11)
 *
 * Build: gcc -O2 -std=c11 -Wall -Wextra -o day2 day2.c
 * Run:   ./day2 input.txt      (or: ./day2 < input.txt)
 *
 * Waypoints repeat: r o y g b v (indices 0..5).
 * Distance from color a to the "next" waypoint of color b:
 *     if index(b) > index(a) -> index(b) - index(a)
 *     else                   -> 6 - index(a) + index(b)   (wraps; a==b => 6)
 *
 * Part 1: start at red ('r'), sum the distance for each instruction in order.
 * Part 2: keep the same multiset of colors but reorder them greedily:
 *         at every move pick the available instruction that travels furthest
 *         (same color = 6, else the farthest forward one). This is the Elves'
 *         trick and yields the maximum total distance.
 *
 * Complexity: O(n) time (6 constant options per step), O(1) space.
 */
#include <stdio.h>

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
    return (b > a) ? (b - a) : (6 - a + b);   /* a == b -> 6 */
}

int main(int argc, char **argv) {
    FILE *fp = (argc > 1) ? fopen(argv[1], "r") : stdin;
    if (!fp) { perror("open"); return 1; }

    long long part1 = 0, n = 0;
    int counts[6] = {0};
    int cur = 0;                 /* start at red waypoint */

    int c;
    while ((c = fgetc(fp)) != EOF) {
        int j = idx((char)c);
        if (j < 0) continue;     /* ignore whitespace / newlines */
        part1 += dist_idx(cur, j);
        cur = j;
        counts[j]++;
        n++;
    }
    if (argc > 1) fclose(fp);

    if (n < 1) { fprintf(stderr, "error: empty program\n"); return 1; }

    /* Part 2: greedy reorder to maximise distance */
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

    printf("Part 1: %lld\n", part1);
    printf("Part 2: %lld\n", part2);
    return 0;
}
