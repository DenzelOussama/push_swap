#!/usr/bin/env python3
import itertools
import subprocess
import sys
from statistics import mean

PROGRAM = sys.argv[1] if len(sys.argv) > 1 else "./a.out"
CHECKER = sys.argv[2] if len(sys.argv) > 2 else "./checker_linux"

def run_case(values):
    args = [str(x) for x in values]

    try:
        result = subprocess.run(
            [PROGRAM, *args],
            text=True,
            capture_output=True,
            timeout=5,
        )
    except subprocess.TimeoutExpired:
        return False, None, "program timed out"

    if result.returncode != 0:
        return False, None, f"program exited with {result.returncode}: {result.stderr.strip()}"

    operations = result.stdout
    op_count = len([line for line in operations.splitlines() if line.strip()])

    try:
        checked = subprocess.run(
            [CHECKER, *args],
            input=operations,
            text=True,
            capture_output=True,
            timeout=5,
        )
    except subprocess.TimeoutExpired:
        return False, op_count, "checker timed out"

    verdict = checked.stdout.strip()
    if checked.returncode != 0 or verdict != "OK":
        return False, op_count, f"checker says {verdict or checked.stderr.strip() or 'error'}"

    return True, op_count, ""

def test_size(n, acceptable, good):
    cases = list(itertools.permutations(range(1, n + 1)))
    counts = []
    failures = []
    for values in cases:
        ok, count, error = run_case(values)
        if not ok:
            failures.append((values, error))
        elif count is not None:
            counts.append(count)

    print(f"\n===== {n} NUMBERS: {len(cases)} permutations =====")
    print(f"Checker success: {len(counts)}/{len(cases)}")
    print(f"Failures:        {len(failures)}")

    if counts:
        print(f"Min operations:  {min(counts)}")
        print(f"Average:         {mean(counts):.2f}")
        print(f"Max operations:  {max(counts)}")
        print(f"Good (<= {good}):        {sum(x <= good for x in counts)}/{len(counts)}")
        print(f"Acceptable (<= {acceptable}): {sum(x <= acceptable for x in counts)}/{len(counts)}")
        print(f"Over acceptable: {sum(x > acceptable for x in counts)}")

    if failures:
        print("\nFirst failures:")
        for values, error in failures[:10]:
            print(f"  {values}: {error}")

if __name__ == "__main__":
    print(f"Program: {PROGRAM}")
    print(f"Checker: {CHECKER}")
    test_size(3, acceptable=5, good=3)
    test_size(5, acceptable=15, good=12)
