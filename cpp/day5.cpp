/*
 * Advent of Code 2026 - Day 5: Rhythmic Factory
 * Language: C++ (C++17)
 *
 * Build: g++ -O2 -std=c++17 -Wall -Wextra -o day5 day5.cpp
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
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

struct Button {
    enum Kind { APPEND, MUL, DIV, REPLACE, OCT, BKSP } kind;
    unsigned long long a = 0;       // numeric operand (append/mul/div)
    unsigned long long pow10 = 1;   // 10^(#digits of append operand)
    std::string sa, sb;             // digit strings for [A->B]
};

static unsigned long long cap128(unsigned __int128 r) {
    return r > UINT64_MAX ? UINT64_MAX : (unsigned long long)r;
}

static unsigned long long apply(const Button &b, unsigned long long v) {
    switch (b.kind) {
        case Button::APPEND: return cap128((unsigned __int128)v * b.pow10 + b.a);
        case Button::MUL:    return cap128((unsigned __int128)v * b.a);
        case Button::DIV:    return b.a ? v / b.a : v;
        case Button::BKSP:   return v / 10;
        case Button::OCT: {
            std::string tmp;
            if (v == 0) tmp = "0";
            while (v) { tmp.push_back(char('0' + (v % 8))); v /= 8; }
            unsigned __int128 r = 0;
            for (auto it = tmp.rbegin(); it != tmp.rend(); ++it) r = r * 10 + (*it - '0');
            return cap128(r);
        }
        case Button::REPLACE: {
            std::string src = std::to_string(v), dst;
            if (b.sa.empty()) return v;
            for (std::size_t i = 0; i < src.size(); ) {
                if (src.compare(i, b.sa.size(), b.sa) == 0) { dst += b.sb; i += b.sa.size(); }
                else dst.push_back(src[i++]);
            }
            unsigned __int128 r = 0;
            for (char ch : dst) r = r * 10 + (ch - '0');
            return cap128(r);
        }
    }
    return v;
}

static std::string toString(unsigned __int128 x) {
    if (!x) return "0";
    std::string s;
    while (x) { s.push_back(char('0' + (x % 10))); x /= 10; }
    std::reverse(s.begin(), s.end());
    return s;
}

int main(int argc, char **argv) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    if (argc > 1) {
        if (!std::freopen(argv[1], "r", stdin)) { std::perror("open"); return 1; }
    }
    std::string all((std::istreambuf_iterator<char>(std::cin)), std::istreambuf_iterator<char>());

    std::vector<Button> btns;
    for (std::size_t i = 0; i < all.size(); i++) {
        if (all[i] != '[') continue;
        std::size_t close = all.find(']', i);
        if (close == std::string::npos) break;
        std::string tok = all.substr(i + 1, close - i - 1);
        i = close;
        if (tok.empty()) continue;
        Button b;
        if (tok == "oct") b.kind = Button::OCT;
        else if (tok == "bksp") b.kind = Button::BKSP;
        else if (tok[0] == '*') { b.kind = Button::MUL; b.a = std::stoull(tok.substr(1)); }
        else if (tok[0] == '/') { b.kind = Button::DIV; b.a = std::stoull(tok.substr(1)); }
        else if (tok.find("->") != std::string::npos) {
            auto p = tok.find("->");
            b.kind = Button::REPLACE; b.sa = tok.substr(0, p); b.sb = tok.substr(p + 2);
        } else {
            b.kind = Button::APPEND; b.a = std::stoull(tok);
            b.pow10 = 1;
            for (char ch : tok) if (ch >= '0' && ch <= '9') b.pow10 *= 10;
        }
        btns.push_back(b);
    }
    if (btns.empty()) { std::cerr << "error: no buttons found\n"; return 1; }

    // ---- Part 1: BFS limited to 3 presses ----
    std::unordered_set<unsigned long long> seen{0};
    std::vector<unsigned long long> frontier{0};
    unsigned __int128 part1 = 0;
    for (int depth = 0; depth < 3; depth++) {
        std::vector<unsigned long long> next;
        for (unsigned long long v : frontier)
            for (const auto &b : btns) {
                unsigned long long w = apply(b, v);
                if (seen.insert(w).second) { next.push_back(w); part1 += w; }
            }
        frontier = std::move(next);
    }

    // ---- Part 2: BFS on the 4-digit screen (values 0..9999) ----
    std::vector<unsigned char> seen2(10000, 0);
    std::vector<unsigned short> queue2;
    queue2.reserve(10000);
    seen2[0] = 1; queue2.push_back(0);
    unsigned long long part2 = 0;
    for (std::size_t head = 0; head < queue2.size(); head++) {
        unsigned long long v = queue2[head];
        for (const auto &b : btns) {
            unsigned long long w = apply(b, v);
            if (w > 9999 || seen2[w]) continue;   // would exceed 4 digits: no-op
            seen2[w] = 1; queue2.push_back((unsigned short)w); part2 += w;
        }
    }

    std::cout << "Part 1: " << toString(part1) << "\n";
    std::cout << "Part 2: " << part2 << "\n";
    return 0;
}
