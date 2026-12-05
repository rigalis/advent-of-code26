/*
 * Advent of Code 2026 - Day 1: Dusty Shed
 * Language: C (C11)
 *
 * Build: gcc -O2 -std=c11 -Wall -Wextra -o day1 day1.c
 * Run:   ./day1 input.txt      (or: ./day1 < input.txt)
 *
 * Approach:
 *   1) Read all IDs (whitespace-separated).
 *   2) Sort so equal IDs are adjacent.
 *   3) Run-length encode into (id, count) entries.
 *   4) Sort entries ascending by (count, id).
 *   5) Part 1 = product of the 3 IDs with the largest counts (end of array).
 *      Part 2 = product of the 3 IDs with the smallest counts (start of array).
 *
 * Complexity: O(n log n) time, O(n) memory.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct { long long id, count; } Entry;

/* ascending by count, ties broken by id (deterministic) */
static int cmp_entry(const void *a, const void *b) {
    const Entry *x = (const Entry *)a;
    const Entry *y = (const Entry *)b;
    if (x->count != y->count) return (x->count > y->count) - (x->count < y->count);
    return (x->id > y->id) - (x->id < y->id);
}

static int cmp_ll(const void *a, const void *b) {
    long long x = *(const long long *)a;
    long long y = *(const long long *)b;
    return (x > y) - (x < y);
}

int main(int argc, char **argv) {
    FILE *fp = (argc > 1) ? fopen(argv[1], "r") : stdin;
    if (!fp) { perror("open"); return 1; }

    size_t cap = 1024, n = 0;
    long long *ids = (long long *)malloc(cap * sizeof(*ids));
    if (!ids) { perror("malloc"); fclose(fp); return 1; }

    long long v;
    while (fscanf(fp, "%lld", &v) == 1) {
        if (n == cap) {
            cap *= 2;
            long long *tmp = (long long *)realloc(ids, cap * sizeof(*ids));
            if (!tmp) { perror("realloc"); free(ids); fclose(fp); return 1; }
            ids = tmp;
        }
        ids[n++] = v;
    }
    if (argc > 1) fclose(fp);

    if (n < 3) { fprintf(stderr, "error: need at least 3 IDs\n"); free(ids); return 1; }

    qsort(ids, n, sizeof(*ids), cmp_ll);

    /* run-length encode into (id, count) entries */
    Entry *ents = (Entry *)malloc(n * sizeof(*ents));
    if (!ents) { perror("malloc"); free(ids); return 1; }

    size_t m = 0;
    for (size_t i = 0; i < n; ) {
        size_t j = i;
        while (j < n && ids[j] == ids[i]) j++;
        ents[m].id = ids[i];
        ents[m].count = (long long)(j - i);
        m++;
        i = j;
    }
    if (m < 3) { fprintf(stderr, "error: need at least 3 distinct IDs\n"); free(ents); free(ids); return 1; }

    qsort(ents, m, sizeof(*ents), cmp_entry);

    long long part1 = 1, part2 = 1;
    for (size_t i = 0; i < 3; i++)     part2 *= ents[i].id;   /* least common */
    for (size_t i = m - 3; i < m; i++) part1 *= ents[i].id;   /* most common  */

    printf("Part 1: %lld\n", part1);
    printf("Part 2: %lld\n", part2);

    free(ents);
    free(ids);
    return 0;
}
