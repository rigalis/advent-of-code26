/*
 * Advent of Code 2026 - Day 3: Foggy Forest
 * Language: C (C11)
 *
 * Build: gcc -O2 -std=c11 -Wall -Wextra -o day3 day3.c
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
 *
 * Complexity: O(R*C*min(R,C)^2) worst case, tiny for puzzle-sized grids.
 *             For the 141x141 input this runs in milliseconds.
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void die(const char *msg) { fprintf(stderr, "error: %s\n", msg); exit(1); }

int main(int argc, char **argv) {
    FILE *fp = (argc > 1) ? fopen(argv[1], "r") : stdin;
    if (!fp) { perror("open"); return 1; }

    char **grid = NULL;
    size_t rows = 0, cap = 0;
    char *line = NULL;
    size_t linecap = 0;
    ssize_t len;
    long cols = -1;

    while ((len = getline(&line, &linecap, fp)) != -1) {
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r' ||
                           line[len - 1] == ' ' || line[len - 1] == '\t'))
            line[--len] = '\0';
        if (len == 0) continue;              /* skip blank lines */
        if (cols < 0) cols = len;
        else if (len != cols) die("ragged grid: inconsistent row lengths");
        if (rows == cap) {
            cap = cap ? cap * 2 : 64;
            grid = realloc(grid, cap * sizeof(*grid));
            if (!grid) die("out of memory");
        }
        grid[rows] = strdup(line);
        if (!grid[rows]) die("out of memory");
        rows++;
    }
    free(line);
    if (argc > 1) fclose(fp);
    if (rows == 0 || cols <= 0) die("empty grid");

    const long R = (long)rows, C = cols;
    #define TREE(rr, cc) ((rr) >= 0 && (rr) < R && (cc) >= 0 && (cc) < C && grid[rr][cc] == '#')

    /* -------- Part 1: axis-aligned squares -------- */
    long long part1 = 0;
    long smax = R < C ? R : C;
    for (long s = 1; s < smax; s++)
        for (long r = 0; r + s < R; r++)
            for (long c = 0; c + s < C; c++)
                if (TREE(r, c) && TREE(r, c + s) && TREE(r + s, c) && TREE(r + s, c + s))
                    part1++;

    /* -------- Part 2: squares at any rotation -------- */
    long long part2 = 0;
    for (long r = 0; r < R; r++) {
        for (long c = 0; c < C; c++) {
            if (!TREE(r, c)) continue;
            long d1max = R - 1 - r;
            if (C - 1 - c < d1max) d1max = C - 1 - c;
            for (long d1 = 1; d1 <= d1max; d1++) {
                long d2max = C - 1 - c - d1;
                if (r < d2max) d2max = r;
                for (long d2 = 0; d2 <= d2max; d2++) {
                    if (TREE(r + d1, c + d2) &&                 /* P+v   */
                        TREE(r + d1 - d2, c + d1 + d2) &&       /* P+v+w */
                        TREE(r - d2, c + d1))                   /* P+w   */
                        part2++;
                }
            }
        }
    }

    printf("Part 1: %lld\n", part1);
    printf("Part 2: %lld\n", part2);

    for (size_t i = 0; i < rows; i++) free(grid[i]);
    free(grid);
    return 0;
}
