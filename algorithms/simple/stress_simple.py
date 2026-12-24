#!/usr/bin/env python3
"""Stress-test a push_swap executable on permutations with disorder < 0.2.

By default this runs ./a.out through ./checker_linux, tests sizes 100 and 500,
creates 20 cases in each of four disorder bands per size, and writes the
current case to nums.txt. Failed cases are saved to failed_nums.txt and the
highest-operation case to worst_nums.txt.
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

# All ranges are strictly below the 0.2 simple-algorithm threshold.
DISORDER_BANDS = [
    ("0.00-0.05", 0.001, 0.049),
    ("0.05-0.10", 0.050, 0.099),
    ("0.10-0.15", 0.100, 0.149),
    ("0.15-0.199", 0.150, 0.199),
]


def make_permutation(size: int, target_disorder: float, rng: random.Random) -> tuple[list[int], float]:
    """Build a permutation with an exact chosen inversion count."""
    max_inversions = size * (size - 1) // 2
    wanted = max(1, min(max_inversions - 1, round(target_disorder * max_inversions)))

    # Each slot labelled m represents one possible inversion contributed
    # when inserting the next-smallest value among m larger values.
    slots = [m for m in range(1, size) for _ in range(m)]
    chosen_slots = rng.sample(slots, wanted)
    digits = [0] * size
    for m in chosen_slots:
        digits[m] += 1

    ranks: list[int] = []
    for m in range(size):
        value = size - m
        ranks.insert(digits[m], value)

    # Map ranks to random distinct signed values while preserving their order.
    values = sorted(rng.sample(range(-2_000_000_000, 2_000_000_001), size))
    numbers = [values[rank - 1] for rank in ranks]
    actual_disorder = wanted / max_inversions
    return numbers, actual_disorder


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
            [program, *args],
            text=True,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            timeout=timeout,
            check=False,
        )
    except subprocess.TimeoutExpired:
        return False, 0, f"program timed out after {timeout:g}s"

    if produced.returncode != 0:
        detail = produced.stderr.strip() or f"program exited with status {produced.returncode}"
        return False, 0, detail

    operations = [line.strip() for line in produced.stdout.splitlines() if line.strip()]
    bad_lines = [line for line in operations if line not in VALID_OPS]
    if bad_lines:
        preview = ", ".join(repr(x) for x in bad_lines[:3])
        return False, len(operations), (
            "program printed something other than operations; "
            f"unexpected line(s): {preview}. The tested executable must print only operations to stdout."
        )

    try:
        checked = subprocess.run(
            [checker, *args],
            input=produced.stdout,
            text=True,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            timeout=timeout,
            check=False,
        )
    except subprocess.TimeoutExpired:
        return False, len(operations), f"checker timed out after {timeout:g}s"

    checker_text = (checked.stdout + "\n" + checked.stderr).strip()
    ok = checked.returncode == 0 and any(line.strip() == "OK" for line in checker_text.splitlines())
    return ok, len(operations), checker_text or f"checker exited with status {checked.returncode}"


def classify(size: int, count: int) -> str:
    if size == 100:
        if count < 700:
            return "excellent"
        if count < 1500:
            return "good"
        if count < 2000:
            return "pass"
        return "over limit"
    if size == 500:
        if count < 5500:
            return "excellent"
        if count < 8000:
            return "good"
        if count < 12000:
            return "pass"
        return "over limit"
    return "not rated"


def main() -> int:
    parser = argparse.ArgumentParser(description="Stress-test push_swap on low-disorder inputs.")
    parser.add_argument("--program", default="./a.out", help="push_swap executable (default: ./a.out)")
    parser.add_argument("--checker", default="./checker_linux", help="checker executable (default: ./checker_linux)")
    parser.add_argument("--cases-per-band", type=int, default=20, help="cases per disorder band and size (default: 20)")
    parser.add_argument("--timeout", type=float, default=10.0, help="timeout per program/checker run in seconds")
    parser.add_argument("--seed", type=int, default=None, help="fixed random seed for repeatable tests")
    parser.add_argument("--sizes", type=int, nargs="+", default=[100, 500], help="input sizes to test")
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
    total = 0
    passed = 0
    failed = 0
    records: dict[int, list[tuple[int, float, str]]] = {n: [] for n in opts.sizes}
    worst: tuple[int, float, int, list[int]] | None = None

    print(f"Program: {program}")
    print(f"Checker: {checker}")
    print(f"Cases: {opts.cases_per_band} per band, sizes {opts.sizes}")
    print("All generated inputs have disorder strictly below 0.2.\n")

    for size in opts.sizes:
        # Include the perfectly sorted edge case (disorder = 0).
        sorted_numbers = list(range(1, size + 1))
        Path("nums.txt").write_text(" ".join(map(str, sorted_numbers)) + "\n")
        ok, operations, message = run_case(program, checker, sorted_numbers, opts.timeout)
        total += 1
        status = "OK" if ok else "FAIL"
        rating = classify(size, operations)
        records[size].append((operations, 0.0, rating))
        if ok:
            passed += 1
        else:
            failed += 1
            Path("failed_nums.txt").write_text(" ".join(map(str, sorted_numbers)) + "\n")
            Path("failed_output.txt").write_text(message + "\n")
        if worst is None or operations > worst[0]:
            worst = (operations, 0.0, size, sorted_numbers)
            Path("worst_nums.txt").write_text(" ".join(map(str, sorted_numbers)) + "\n")
        print(f"[{status}] n={size:3} band=sorted    disorder=0.0000 ops={operations:5} ({rating})")
        if not ok:
            print(f"       {message}")

        for band_name, low, high in DISORDER_BANDS:
            for case_index in range(1, opts.cases_per_band + 1):
                target = rng.uniform(low, high)
                numbers, disorder = make_permutation(size, target, rng)
                Path("nums.txt").write_text(" ".join(map(str, numbers)) + "\n")

                ok, operations, message = run_case(program, checker, numbers, opts.timeout)
                total += 1
                status = "OK" if ok else "FAIL"
                rating = classify(size, operations)
                records[size].append((operations, disorder, rating))

                if ok:
                    passed += 1
                else:
                    failed += 1
                    Path("failed_nums.txt").write_text(" ".join(map(str, numbers)) + "\n")
                    Path("failed_output.txt").write_text(message + "\n")

                if worst is None or operations > worst[0]:
                    worst = (operations, disorder, size, numbers)
                    Path("worst_nums.txt").write_text(" ".join(map(str, numbers)) + "\n")

                print(
                    f"[{status}] n={size:3} band={band_name:9} "
                    f"case={case_index:02}/{opts.cases_per_band} "
                    f"disorder={disorder:.4f} ops={operations:5} ({rating})"
                )
                if not ok:
                    print(f"       {message}")

    print("\n================ SUMMARY ================")
    print(f"Checker success: {passed}/{total}")
    print(f"Failures:        {failed}")
    for size, values in records.items():
        counts = [item[0] for item in values]
        if not counts:
            continue
        print(
            f"n={size}: min={min(counts)}, average={statistics.mean(counts):.1f}, "
            f"max={max(counts)}"
        )
        tally = {name: sum(1 for item in values if item[2] == name)
                 for name in ("excellent", "good", "pass", "over limit")}
        print("    " + ", ".join(f"{name}: {count}" for name, count in tally.items()))

    if worst:
        print(f"Worst case: n={worst[2]}, ops={worst[0]}, disorder={worst[1]:.4f} (saved to worst_nums.txt)")
    print("Current/last input: nums.txt")
    if failed:
        print("Failed input and details: failed_nums.txt and failed_output.txt")
    print("=========================================")

    return 0 if failed == 0 else 1


if __name__ == "__main__":
    raise SystemExit(main())
