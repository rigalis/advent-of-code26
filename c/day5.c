/*
 * Advent of Code 2026 - Day 5: Rhythmic Factory
 * Language: C (C11)
 *
 * Build: gcc -O2 -std=c11 -Wall -Wextra -o day5 day5.c
 * Run:   ./day5 input.txt      (or: ./day5 < input.txt)
 *
 * The screen starts at 0.  Button kinds (A, B are digit strings):
 *   [A]      append A to the displayed value (0 is replaced by A)
 *   [*A]     multiply by A
 *   [/A]     floor-divide by A
 *   [A->B]   replace every occurrence of A in the digits with B
 *   [oct]    reinterpret the octal digits as a decimal number (123 -> 173)
 *   [bksp]   delete the rightmost digit (single digit -> 0)
 *
 * Part 1: sum of every distinct value reachable in at most 3 presses
 *         (including the starting 0).
 * Part 2: sum of every distinct reachable value with unlimited presses,
 *         but a press that would exceed four digits (> 9999) does nothing.
 *         BFS over the finite set {0..9999}.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void die(const char *m) { fprintf(stderr, "error: %s\n", m); exit(1); }

typedef enum { B_APPEND, B_MUL, B_DIV, B_REPLACE, B_OCT, B_BKSP } Kind;
typedef struct {
    Kind kind;
    unsigned long long a;      /* numeric operand (append/mul/div) */
    unsigned long long pow10;  /* 10^(#digits of append operand)  */
    char sa[32], sb[32];       /* digit strings for [A->B]        */
} Button;

static unsigned long long cap128(__int128 r) {
    return r > UINT64_MAX ? UINT64_MAX : (unsigned long long)r;
}

static unsigned long long apply(const Button *b, unsigned long long v) {
    switch (b->kind) {
        case B_APPEND: return cap128((__int128)v * b->pow10 + b->a);
        case B_MUL:    return cap128((__int128)v * b->a);
        case B_DIV:    return b->a ? v / b->a : v;
        case B_BKSP:   return v / 10;
        case B_OCT: {
            char tmp[32]; int t = 0;
            if (v == 0) tmp[t++] = '0';
            while (v) { tmp[t++] = (char)('0' + (v % 8)); v /= 8; }
            __int128 r = 0;
            for (int i = t - 1; i >= 0; i--) r = r * 10 + (tmp[i] - '0');
            return cap128(r);
        }
        case B_REPLACE: {
            char src[32]; snprintf(src, sizeof src, "%llu", v);
            char dst[128]; size_t o = 0, alen = strlen(b->sa);
            for (size_t i = 0; src[i]; ) {
                if (alen && strncmp(src + i, b->sa, alen) == 0) {
                    for (const char *p = b->sb; *p && o < sizeof dst - 1; p++) dst[o++] = *p;
                    i += alen;
                } else dst[o++] = src[i++];
            }
            dst[o] = '\0';
            __int128 r = 0;
            for (size_t i = 0; dst[i]; i++) r = r * 10 + (dst[i] - '0');
            return cap128(r);
        }
    }
    return v;
}

static void print_u128(unsigned __int128 x) {
    char buf[48]; int t = 0;
    if (!x) { putchar('0'); return; }
    while (x) { buf[t++] = (char)('0' + (x % 10)); x /= 10; }
    while (t) putchar(buf[--t]);
}

int main(int argc, char **argv) {
    FILE *fp = (argc > 1) ? fopen(argv[1], "r") : stdin;
    if (!fp) { perror("open"); return 1; }
    char *all = NULL; size_t alen = 0, acap = 0;
    char chunk[4096]; size_t r;
    while ((r = fread(chunk, 1, sizeof chunk, fp)) > 0) {
        if (alen + r + 1 > acap) { acap = (alen + r + 1) * 2; all = realloc(all, acap); if (!all) die("oom"); }
        memcpy(all + alen, chunk, r); alen += r;
    }
    if (argc > 1) fclose(fp);
    if (!all) die("empty input");
    all[alen] = '\0';

    Button *btns = NULL; size_t nb = 0, bcap = 0;
    for (size_t i = 0; all[i]; i++) {
        if (all[i] != '[') continue;
        char *close = strchr(all + i, ']');
        if (!close) break;
        size_t tlen = (size_t)(close - (all + i + 1));
        char tok[64]; if (tlen >= sizeof tok) tlen = sizeof tok - 1;
        memcpy(tok, all + i + 1, tlen); tok[tlen] = '\0';
        i = (size_t)(close - all);
        if (!tlen) continue;

        if (nb == bcap) { bcap = bcap ? bcap * 2 : 16; btns = realloc(btns, bcap * sizeof *btns); if (!btns) die("oom"); }
        Button *b = &btns[nb]; memset(b, 0, sizeof *b);
        if (!strcmp(tok, "oct")) b->kind = B_OCT;
        else if (!strcmp(tok, "bksp")) b->kind = B_BKSP;
        else if (tok[0] == '*') { b->kind = B_MUL; b->a = strtoull(tok + 1, NULL, 10); }
        else if (tok[0] == '/') { b->kind = B_DIV; b->a = strtoull(tok + 1, NULL, 10); }
        else if (strstr(tok, "->")) {
            char *arrow = strstr(tok, "->");
            b->kind = B_REPLACE;
            snprintf(b->sa, sizeof b->sa, "%.*s", (int)(arrow - tok), tok);
            snprintf(b->sb, sizeof b->sb, "%s", arrow + 2);
        } else {
            b->kind = B_APPEND; b->a = strtoull(tok, NULL, 10); b->pow10 = 1;
            for (const char *p = tok; *p; p++) if (*p >= '0' && *p <= '9') b->pow10 *= 10;
        }
        nb++;
    }
    if (!nb) die("no buttons found");

    /* ---- Part 1: BFS limited to 3 presses (linear-search seen set) ---- */
    unsigned long long *seen = NULL; size_t sn = 0, scap = 0;
    unsigned long long *front = NULL, *next = NULL; size_t fn = 0, nn = 0, fcap = 0, ncap = 0;
    #define PUSH(arr, n_, cap_, val) do { if ((n_)==(cap_)){ (cap_)=(cap_)?(cap_)*2:64; (arr)=realloc((arr),(cap_)*sizeof*(arr)); if(!(arr)) die("oom"); } (arr)[(n_)++]=(val); } while(0)
    PUSH(seen, sn, scap, 0);
    PUSH(front, fn, fcap, 0);
    unsigned __int128 part1 = 0;                 /* 0 contributes nothing */
    for (int depth = 0; depth < 3; depth++) {
        nn = 0;
        for (size_t i = 0; i < fn; i++) for (size_t j = 0; j < nb; j++) {
            unsigned long long w = apply(&btns[j], front[i]);
            int found = 0; for (size_t k = 0; k < sn; k++) if (seen[k] == w) { found = 1; break; }
            if (!found) { PUSH(seen, sn, scap, w); PUSH(next, nn, ncap, w); part1 += w; }
        }
        unsigned long long *tmp = front; front = next; next = tmp;
        size_t t = fn; fn = nn; nn = t; size_t tc = fcap; fcap = ncap; ncap = tc;
    }

    /* ---- Part 2: BFS on the 4-digit screen (values 0..9999) ---- */
    static unsigned char seen2[10000];
    static unsigned short queue2[10000];
    size_t head = 0, tail = 0;
    seen2[0] = 1; queue2[tail++] = 0;
    unsigned long long part2 = 0;
    while (head < tail) {
        unsigned long long v = queue2[head++];
        for (size_t j = 0; j < nb; j++) {
            unsigned long long w = apply(&btns[j], v);
            if (w > 9999 || seen2[w]) continue;   /* would exceed 4 digits: no-op */
            seen2[w] = 1; queue2[tail++] = (unsigned short)w; part2 += w;
        }
    }

    printf("Part 1: "); print_u128(part1); putchar('\n');
    printf("Part 2: %llu\n", part2);

    free(seen); free(front); free(next); free(btns); free(all);
    return 0;
}
