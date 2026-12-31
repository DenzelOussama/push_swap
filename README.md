*This project has been created as part of the 42 curriculum by kbaaalla, olgarh.*

# push_swap

## Description

`push_swap` is a sorting algorithm project from the 42 curriculum. The goal is to sort a stack of integers using a strictly limited set of operations, and to do so with the smallest possible number of instructions.

We are given two stacks, **a** and **b**, initially filled with the (unique) integers passed as command-line arguments, and a fixed set of 11 operations:

| Operation | Effect |
|-----------|--------|
| `sa` / `sb` / `ss` | Swap the first two elements of a / b / both |
| `pa` / `pb` | Push the top of one stack onto the other (a↔b) |
| `ra` / `rb` / `rr` | Rotate stack a / b / both up by one (first element becomes last) |
| `rra` / `rrb` / `rrr` | Reverse rotate stack a / b / both (last element becomes first) |

The program (`push_swap`) must print a list of operations that, executed in order, leaves stack **a** sorted in ascending order and stack **b** empty. A companion program (`checker`, the bonus) reads those operations and verifies the result.

### Strategies

This implementation offers **four selectable sorting strategies**, plus a benchmark mode:

| Flag | Strategy | Complexity class |
|------|----------|------------------|
| `--simple` | Selection sort: repeatedly bring the minimum of a to the top, push to b, push everything back | O(n²) |
| `--medium` | Chunked sorting: rank the values, push them to b in √n-sized chunks, then pull them back largest-first | O(n√n) |
| `--complex` | Radix sort (binary LSD): rank the values and partition a↔b bit by bit | O(n log n) |
| `--adaptive` (default) | Measures the *disorder* of the input (percentage of misordered pairs) and picks the best strategy: low disorder → simple, medium → medium, high → complex | mixed |

A `--bench` flag makes the program print statistics to **stderr** (disorder percentage, chosen strategy with its complexity class, total operation count, and per-operation counts) while keeping the instructions themselves on stdout.

## Instructions

### Compilation

```sh
make          # builds ./push_swap
make bonus    # builds ./checker
make clean    # removes object files
make fclean   # removes objects + executables
make re       # fclean + all
```

The Makefile compiles with `cc -Wall -Wextra -Werror`. No relinking happens on repeated `make` calls.

### Usage

```sh
./push_swap 2 1 3                     # prints sorting operations, one per line
./push_swap --complex 5 4 3 2 1       # force a specific strategy
./push_swap --bench --adaptive 9 0 4  # instructions on stdout, stats on stderr

ARG="5 4 3 2 1"; ./push_swap $ARG | ./checker $ARG   # prints OK if sorted correctly
```

Arguments may be given as separate parameters or as a single quoted string containing spaces. Invalid input (non-numeric, duplicated values, values beyond INT_MAX/INT_MIN) makes the program print `Error` followed by a newline on **stderr**. With no arguments, the program displays nothing and exits.

### Repository layout

```
main.c                  entry point, strategy dispatch, cleanup
parsing/                argument validation, split, atoi, list helpers
operations/             the 11 stack operations
algorithms/simple/      O(n²) selection strategy + sort_three/sort_five
algorithms/medium/      O(n√n) chunked strategy
algorithms/complex/     O(n log n) radix strategy
algorithms/adaptive/    disorder-based strategy selector
src/                    sort-back helpers, utilities (ranks, sorted check)
disorder/               benchmark/disorder computation and printing
ft_printf/              our own printf (from a previous project)
bonus/                  checker program (GNL-based instruction reader)
```

## Algorithm choices and justification

### Simple — O(n²) selection
Every step finds the minimum of stack a, rotates it to the top (choosing `ra` or `rra` by shortest distance), pushes it to b, and finally pushes everything back with `pa`. This is a classic selection sort: always n²/2 comparisons and at most ~n rotations per element. We kept it because it is trivially correct and optimal for very small or nearly-sorted stacks — and it serves as the baseline the other strategies are measured against.

### Medium — O(n√n) chunked strategy
Values are first mapped to their ranks (0 to n−1), removing any dependence on the actual values. The stack is then processed in chunks of size √n: elements whose rank falls in the current chunk are pushed to b; the rest are rotated past. Because each chunk contains √n elements, scanning the whole stack costs n × √n rotations in the worst case. Pulling back is done largest-rank-first (`rb`/`rrb` to bring the max to the top of b, then `pa`), which guarantees a sorted reconstruction. We chose √n because it balances the cost of the push phase against the cost of the pull-back phase — the textbook crossover between O(n²) and fully partition-based approaches.

### Complex — O(n log n) binary radix
Again working on ranks, the algorithm inspects bits one by one (`amount = log₂(size)` passes): elements with a 0 at the current bit position are pushed to b, elements with a 1 are rotated, then everything is pushed back. Each pass is a stable partition, so after k passes the stack is ordered by the lowest k bits — the standard LSD radix sort. It is the natural O(n log n) fit for push_swap's operation set: sorting by *rank* makes it value-independent, and each of the log₂(n) passes does O(n) work.

### Adaptive — disorder-driven selection
Before sorting, the program computes a *disorder* score (fraction of adjacent pairs that are misordered, expressed as a percentage). Small disorder means few rotations are enough → `simple`; moderate disorder → `medium`; high disorder → `complex` (radix pays off only when the stack is genuinely shuffled). This mirrors practical hybrid sorters (like real-world introsort/Timsort behavior): using cheap algorithms when the data is already mostly ordered and reserving the asymptotically better algorithm for the worst cases. This is the default when no flag is given.

### Special cases
Sizes 1, 2 and 3 use dedicated minimal-op branches (at most 2 operations for 3 numbers, ≤ 5 for 5 numbers) since generic algorithms never beat hand-optimized cases at that scale.

## Contributions

- **kbaaalla**: stack operations (`operations/`), the medium/chunked strategy, the adaptive selector, disorder computation and benchmark output (`disorder/`), the bonus `checker` program (GNL-based), `Makefile` and project scaffolding, and the shared header.
- **olgarh**: argument parsing and validation (`parsing/` — split, atoi with overflow check, duplicate detection), the simple and complex (radix) strategies, `main.c` dispatch and cleanup, and norm compliance passes over the codebase.

Both contributors reviewed and debugged all parts together, and each can explain and defend the full codebase.

## Resources

- 42 subject: `push_swap` subject PDF (intra.42.fr)
- **Sorting algorithms overview** — Wikipedia: [Selection sort](https://en.wikipedia.org/wiki/Selection_sort), [Radix sort](https://en.wikipedia.org/wiki/Radix_sort)
- **Chunking trade-offs** — discussions of √n decomposition and cost balancing (see "√n algorithms" literature and community write-ups on push_swap strategies)
- **GeeksforGeeks** — reference pages for selection sort, radix sort, and stack-based sorting puzzles
- **GNL and ft_printf** — our own implementations from previous 42 projects, reused here
- **AI usage declaration**: AI was used as a learning aid, not to write the project: debugging help for three specific bugs (rank assignment in the small-size sorts, a wrong operation-dispatcher call in the 5-number sort, and a no-argument edge case in parsing), advice on test methodology (exhaustive permutation testing and independent operation-list simulation), and assistance drafting this README from our own commit history and code. Algorithm design, implementation, all submitted code, and the defense material are our own work.