#!/usr/bin/env python3
"""Stress-test push_swap on medium/high inversion-based disorder.

Defaults:
  program: ./a.out
  checker: ./checker_linux
  sizes: 100 and 500
  20 random cases in each of four disorder bands, plus sorted and reversed
  edge cases for each size (162 cases total).

The generated permutations have an exact inversion count for each case.
"""
from __future__ import annotations

import argparse
import os
import random
import statistics
import subprocess
import sys
from pathlib import Path

VALID_OPS = {
    "sa", "sb", "ss", "pa", "pb", "ra", "rb", "rr",
    "rra", "rrb", "rrr",
}

BANDS = [
    ("0.20-0.39", 0.200, 0.399),
    ("0.40-0.59", 0.400, 0.599),
    ("0.60-0.79", 0.600, 0.799),
    ("0.80-0.99", 0.800, 0.990),
]


def make_permutation(size: int, target: float, rng: random.Random) -> tuple[list[int], float]:
    """Return a permutation with exactly round(target * max_inversions) inversions."""
    max_inv = size * (size - 1) // 2
    wanted = max(1, min(max_inv - 1, round(target * max_inv)))

    # Inserting the next-smallest value at index p creates exactly p inversions.
    # There are m possible inversion slots when m larger values already exist.
    slots = [m for m in range(1, size) for _ in range(m)]
    selected = rng.sample(slots, wanted)
    insertion_positions = [0] * size
    for m in selected:
        insertion_positions[m] += 1

    ranks: list[int] = []
    for m in range(size):
        ranks.insert(insertion_positions[m], size - m)

    # Map ranks to random unique signed ints while preserving relative order.
    sorted_values = sorted(rng.sample(range(-2_000_000_000, 2_000_000_001), size))
    numbers = [sorted_values[rank - 1] for rank in ranks]
    return numbers, wanted / max_inv


def resolve_executable(value: str) -> str:
    path = Path(value)
    if path.parent == Path("."):
        path = Path.cwd() / path
    if not path.exists():
        raise FileNotFoundError(f"Executable not found: {value}")
    if not os.access(path, os.X_OK):
        raise PermissionError(f"Not executable: {value} (run chmod +x {value})")
    return str(path)


def run_case(program: str, checker: str, numbers: list[int], timeout: float) -> tuple[bool, int, str]:
    args = [str(x) for x in numbers]
    try:
        produced = subprocess.run(
            [program, *args], text=True, stdout=subprocess.PIPE,
            stderr=subprocess.PIPE, timeout=timeout, check=False,
        )
    except subprocess.TimeoutExpired:
        return False, 0, f"program timed out after {timeout:g}s"

    if produced.returncode != 0:
        return False, 0, produced.stderr.strip() or f"program exited with status {produced.returncode}"

    operations = [line.strip() for line in produced.stdout.splitlines() if line.strip()]
    invalid = [line for line in operations if line not in VALID_OPS]
    if invalid:
        return False, len(operations), (
            "program printed non-operation output to stdout: " + repr(invalid[:3])
        )

    try:
        checked = subprocess.run(
            [checker, *args], input=produced.stdout, text=True,
            stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=timeout, check=False,
        )
    except subprocess.TimeoutExpired:
        return False, len(operations), f"checker timed out after {timeout:g}s"

    check_text = (checked.stdout + "\n" + checked.stderr).strip()
    ok = checked.returncode == 0 and any(line.strip() == "OK" for line in check_text.splitlines())
    return ok, len(operations), check_text or f"checker exited with status {checked.returncode}"


def rating(size: int, count: int) -> str:
    if size == 100:
        return "excellent" if count < 700 else "good" if count < 1500 else "pass" if count < 2000 else "over limit"
    if size == 500:
        return "excellent" if count < 5500 else "good" if count < 8000 else "pass" if count < 12000 else "over limit"
    return "not rated"


def main() -> int:
    parser = argparse.ArgumentParser(description="Stress-test simple push_swap on disorder >= 0.2.")
    parser.add_argument("--program", default="./a.out", help="push_swap executable (default: ./a.out)")
    parser.add_argument("--checker", default="./checker_linux", help="checker executable (default: ./checker_linux)")
    parser.add_argument("--cases-per-band", type=int, default=20)
    parser.add_argument("--timeout", type=float, default=10.0)
    parser.add_argument("--seed", type=int, default=None)
    parser.add_argument("--sizes", type=int, nargs="+", default=[100, 500])
    opts = parser.parse_args()
    if opts.cases_per_band < 1 or any(n < 2 for n in opts.sizes):
        parser.error("cases-per-band must be positive and sizes must be at least 2")

    try:
        program = resolve_executable(opts.program)
        checker = resolve_executable(opts.checker)
    except (FileNotFoundError, PermissionError) as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 2

    rng = random.Random(opts.seed)
    records: dict[int, list[tuple[int, float, str]]] = {n: [] for n in opts.sizes}
    total = passed = failed = 0
    worst: tuple[int, float, int, list[int]] | None = None

    print(f"Program: {program}\nChecker: {checker}")
    print(f"Cases: {opts.cases_per_band} per band, sizes {opts.sizes}")
    print("Disorder bands: 0.20-0.39, 0.40-0.59, 0.60-0.79, 0.80-0.99, plus sorted/reversed edges.\n")

    for size in opts.sizes:
        edge_cases = [("sorted", list(range(1, size + 1)), 0.0),
                      ("reversed", list(range(size, 0, -1)), 1.0)]
        for name, numbers, disorder in edge_cases:
            Path("nums.txt").write_text(" ".join(map(str, numbers)) + "\n")
            ok, ops, message = run_case(program, checker, numbers, opts.timeout)
            total += 1
            passed += int(ok)
            failed += int(not ok)
            score = rating(size, ops)
            records[size].append((ops, disorder, score))
            if worst is None or ops > worst[0]:
                worst = (ops, disorder, size, numbers)
                Path("worst_nums.txt").write_text(" ".join(map(str, numbers)) + "\n")
            print(f"[{'OK' if ok else 'FAIL'}] n={size:3} {name:8} disorder={disorder:.4f} ops={ops:5} ({score})")
            if not ok:
                Path("failed_nums.txt").write_text(" ".join(map(str, numbers)) + "\n")
                Path("failed_output.txt").write_text(message + "\n")
                print("       " + message)

        for band_name, low, high in BANDS:
            for i in range(1, opts.cases_per_band + 1):
                target = rng.uniform(low, high)
                numbers, disorder = make_permutation(size, target, rng)
                Path("nums.txt").write_text(" ".join(map(str, numbers)) + "\n")
                ok, ops, message = run_case(program, checker, numbers, opts.timeout)
                total += 1
                passed += int(ok)
                failed += int(not ok)
                score = rating(size, ops)
                records[size].append((ops, disorder, score))
                if worst is None or ops > worst[0]:
                    worst = (ops, disorder, size, numbers)
                    Path("worst_nums.txt").write_text(" ".join(map(str, numbers)) + "\n")
                print(f"[{'OK' if ok else 'FAIL'}] n={size:3} band={band_name:9} case={i:02}/{opts.cases_per_band} disorder={disorder:.4f} ops={ops:5} ({score})")
                if not ok:
                    Path("failed_nums.txt").write_text(" ".join(map(str, numbers)) + "\n")
                    Path("failed_output.txt").write_text(message + "\n")
                    print("       " + message)

    print("\n================ SUMMARY ================")
    print(f"Checker success: {passed}/{total}")
    print(f"Failures:        {failed}")
    for size, values in records.items():
        ops_values = [x[0] for x in values]
        counts = {label: sum(x[2] == label for x in values)
                  for label in ("excellent", "good", "pass", "over limit")}
        print(f"n={size}: min={min(ops_values)}, average={statistics.mean(ops_values):.1f}, max={max(ops_values)}")
        print("    " + ", ".join(f"{k}: {v}" for k, v in counts.items()))
    if worst:
        print(f"Worst case: n={worst[2]}, ops={worst[0]}, disorder={worst[1]:.4f} (saved to worst_nums.txt)")
    print("Current/last input: nums.txt")
    if failed:
        print("Failed input/details: failed_nums.txt and failed_output.txt")
    print("=========================================")
    return 0 if failed == 0 else 1


if __name__ == "__main__":
    raise SystemExit(main())
