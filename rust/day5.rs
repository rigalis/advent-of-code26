/*
 * Advent of Code 2026 - Day 5: Rhythmic Factory
 * Language: Rust
 *
 * Build: rustc -O -o day5 day5.rs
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
 * Part 1: sum of every distinct value reachable in at most 3 presses.
 * Part 2: sum of every distinct reachable value with unlimited presses,
 *         but a press exceeding four digits (> 9999) does nothing.
 *         BFS over the finite set {0..9999}.
 */
use std::collections::HashSet;
use std::io::{self, Read};

#[derive(Debug, Clone)]
enum Button {
    Append { value: u128, pow10: u128 },
    Mul(u128),
    Div(u128),
    Replace { from: String, to: String },
    Oct,
    Bksp,
}

fn cap(x: u128) -> u64 {
    if x > u64::MAX as u128 { u64::MAX } else { x as u64 }
}

fn parse_num(s: &str) -> u128 {
    s.parse::<u128>().unwrap_or(0)
}

fn apply(b: &Button, v: u64) -> u64 {
    match b {
        Button::Append { value, pow10 } => cap(v as u128 * pow10 + value),
        Button::Mul(a) => cap(v as u128 * a),
        Button::Div(a) => {
            if *a == 0 { v } else { cap(v as u128 / a) }
        }
        Button::Bksp => v / 10,
        Button::Oct => {
            let oct = format!("{:o}", v);
            let mut r: u128 = 0;
            for ch in oct.bytes() { r = r * 10 + (ch - b'0') as u128; }
            cap(r)
        }
        Button::Replace { from, to } => {
            if from.is_empty() { return v; }
            let src = v.to_string();
            let mut dst = String::new();
            let mut i = 0;
            while i < src.len() {
                if src[i..].starts_with(from.as_str()) {
                    dst.push_str(to);
                    i += from.len();
                } else {
                    dst.push(src.as_bytes()[i] as char);
                    i += 1;
                }
            }
            let mut r: u128 = 0;
            for ch in dst.bytes() { r = r * 10 + (ch - b'0') as u128; }
            cap(r)
        }
    }
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    let text: String = if args.len() > 1 {
        std::fs::read_to_string(&args[1]).unwrap_or_else(|e| {
            eprintln!("open {}: {}", args[1], e);
            std::process::exit(1);
        })
    } else {
        let mut s = String::new();
        io::stdin().read_to_string(&mut s).expect("read stdin");
        s
    };

    // ---- parse buttons: every [...] token ----
    let mut buttons: Vec<Button> = Vec::new();
    let bytes = text.as_bytes();
    let mut i = 0;
    while i < bytes.len() {
        if bytes[i] != b'[' { i += 1; continue; }
        let Some(rel) = text[i..].find(']') else { break };
        let tok = &text[i + 1..i + rel];
        i += rel + 1;
        if tok.is_empty() { continue; }
        let b = if tok == "oct" {
            Button::Oct
        } else if tok == "bksp" {
            Button::Bksp
        } else if let Some(rest) = tok.strip_prefix('*') {
            Button::Mul(parse_num(rest))
        } else if let Some(rest) = tok.strip_prefix('/') {
            Button::Div(parse_num(rest))
        } else if let Some(p) = tok.find("->") {
            Button::Replace { from: tok[..p].to_string(), to: tok[p + 2..].to_string() }
        } else {
            let digits = tok.bytes().filter(|c| c.is_ascii_digit()).count() as u32;
            Button::Append { value: parse_num(tok), pow10: 10u128.pow(digits) }
        };
        buttons.push(b);
    }
    if buttons.is_empty() {
        eprintln!("error: no buttons found");
        std::process::exit(1);
    }

    // ---- Part 1: BFS limited to 3 presses ----
    let mut seen: HashSet<u64> = HashSet::new();
    seen.insert(0);
    let mut frontier: Vec<u64> = vec![0];
    let mut part1: u128 = 0;
    for _ in 0..3 {
        let mut next: Vec<u64> = Vec::new();
        for &v in &frontier {
            for b in &buttons {
                let w = apply(b, v);
                if seen.insert(w) {
                    next.push(w);
                    part1 += w as u128;
                }
            }
        }
        frontier = next;
    }

    // ---- Part 2: BFS on the 4-digit screen (values 0..9999) ----
    let mut seen2 = [false; 10000];
    let mut queue: Vec<u16> = Vec::with_capacity(10000);
    seen2[0] = true;
    queue.push(0);
    let mut part2: u64 = 0;
    let mut head = 0;
    while head < queue.len() {
        let v = queue[head] as u64;
        head += 1;
        for b in &buttons {
            let w = apply(b, v);
            if w > 9999 || seen2[w as usize] { continue; }   // > 4 digits: no-op
            seen2[w as usize] = true;
            queue.push(w as u16);
            part2 += w;
        }
    }

    println!("Part 1: {}", part1);
    println!("Part 2: {}", part2);
}
