/*
 * Advent of Code 2026 - Day 4: Perilous Pier
 * Language: C (C11)
 *
 * Build: gcc -O2 -std=c11 -Wall -Wextra -o day4 day4.c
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
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void die(const char *msg) { fprintf(stderr, "error: %s\n", msg); exit(1); }

static int is_valid(char c) {
    return c == 'r' || c == 'o' || c == 'y' || c == 'g' || c == 'b' || c == 'v' || c == '?';
}

/* smallest printer-program length that can print barcode s[0..n) */
static long long min_program(const char *s, size_t n) {
    if (n == 0) return 0;

    char *bad = (char *)calloc(n, 1);          /* bad[d]: some conflict at distance d */
    if (!bad) die("out of memory");

    size_t m = 0;                              /* known-colour positions */
    for (size_t i = 0; i < n; i++) if (s[i] != '?') m++;
    size_t *pos = (size_t *)malloc((m ? m : 1) * sizeof(*pos));
    char *col = (char *)malloc(m ? m : 1);
    if (!pos || !col) die("out of memory");
    size_t k = 0;
    for (size_t i = 0; i < n; i++)
        if (s[i] != '?') { pos[k] = i; col[k] = s[i]; k++; }

    for (size_t i = 0; i < m; i++)
        for (size_t j = i + 1; j < m; j++)
            if (col[i] != col[j]) bad[pos[j] - pos[i]] = 1;

    free(pos); free(col);

    for (size_t p = 1; p <= n; p++) {
        int ok = 1;
        for (size_t d = p; d < n; d += p)
            if (bad[d]) { ok = 0; break; }
        if (ok) { free(bad); return (long long)p; }
    }
    free(bad);
    return (long long)n;                        /* unreachable: p == n always works */
}

int main(int argc, char **argv) {
    FILE *fp = (argc > 1) ? fopen(argv[1], "r") : stdin;
    if (!fp) { perror("open"); return 1; }

    char **lines = NULL; size_t nlines = 0, lcap = 0;
    char *all = NULL;    size_t alen = 0, acap = 0;   /* concatenation for Part 2 */

    char *buf = NULL; size_t bufcap = 0; ssize_t len;
    while ((len = getline(&buf, &bufcap, fp)) != -1) {
        /* keep only barcode characters (drops whitespace/newlines) */
        ssize_t w = 0;
        for (ssize_t i = 0; i < len; i++) if (is_valid(buf[i])) buf[w++] = buf[i];
        buf[w] = '\0';
        if (w == 0) continue;

        if (nlines == lcap) { lcap = lcap ? lcap * 2 : 64; lines = realloc(lines, lcap * sizeof(*lines)); if (!lines) die("oom"); }
        lines[nlines] = strdup(buf); if (!lines[nlines]) die("oom"); nlines++;

        if (alen + (size_t)w + 1 > acap) { acap = (alen + w + 1) * 2; all = realloc(all, acap); if (!all) die("oom"); }
        memcpy(all + alen, buf, (size_t)w); alen += (size_t)w; all[alen] = '\0';
    }
    free(buf);
    if (argc > 1) fclose(fp);
    if (nlines == 0) die("empty input");

    long long part1 = 0;
    for (size_t i = 0; i < nlines; i++) part1 += min_program(lines[i], strlen(lines[i]));
    long long part2 = min_program(all ? all : "", alen);

    printf("Part 1: %lld\n", part1);
    printf("Part 2: %lld\n", part2);

    for (size_t i = 0; i < nlines; i++) free(lines[i]);
    free(lines); free(all);
    return 0;
}
