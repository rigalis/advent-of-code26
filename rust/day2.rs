/*
 * Advent of Code 2026 - Day 2: Fulminating Farmland
 * Language: Rust
 *
 * Build: rustc -O -o day2 day2.rs
 * Run:   ./day2 input.txt      (or: ./day2 < input.txt)
 *
 * Waypoints repeat: r o y g b v (indices 0..5).
 * Distance from color a to the next waypoint of color b:
 *     index(b) > index(a) ? index(b) - index(a) : 6 - index(a) + index(b)
 *     (so a == b costs a full cycle = 6)
 *
 * Part 1: start at red, sum distances following the program in order.
 * Part 2: reorder the same multiset greedily, always playing the available
 *         instruction that moves furthest from the current position.
 *
 * Complexity: O(n) time, O(1) space.
 */
use std::io::{self, Read};

fn idx(c: u8) -> Option<usize> {
    match c {
        b'r' => Some(0),
        b'o' => Some(1),
        b'y' => Some(2),
        b'g' => Some(3),
        b'b' => Some(4),
        b'v' => Some(5),
        _ => None,
    }
}

fn dist(a: usize, b: usize) -> u64 {
    if b > a {
        (b - a) as u64
    } else {
        (6 - a + b) as u64 // a == b -> 6
    }
}

fn main() {
    let args: Vec<String> = std::env::args().collect();

    let mut data = Vec::new();
    if args.len() > 1 {
        data = std::fs::read(&args[1]).unwrap_or_else(|e| {
            eprintln!("open {}: {}", args[1], e);
            std::process::exit(1);
        });
    } else {
        io::stdin()
            .read_to_end(&mut data)
            .expect("failed to read stdin");
    }

    let mut part1: u64 = 0;
    let mut counts = [0u64; 6];
    let mut cur: usize = 0; // start at red
    let mut n: u64 = 0;

    for &ch in &data {
        if let Some(j) = idx(ch) {
            part1 += dist(cur, j);
            cur = j;
            counts[j] += 1;
            n += 1;
        }
    }

    if n == 0 {
        eprintln!("error: empty program");
        std::process::exit(1);
    }

    // Part 2: greedy reorder to maximise distance
    let mut part2: u64 = 0;
    let mut rem = n;
    let mut cur2: usize = 0;
    while rem > 0 {
        let mut best: usize = 0;
        let mut bestd: i64 = -1;
        for j in 0..6 {
            if counts[j] > 0 {
                let d = dist(cur2, j) as i64;
                if d > bestd {
                    bestd = d;
                    best = j;
                }
            }
        }
        part2 += bestd as u64;
        counts[best] -= 1;
        rem -= 1;
        cur2 = best;
    }

    println!("Part 1: {}", part1);
    println!("Part 2: {}", part2);
}
