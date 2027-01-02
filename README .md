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
| `--complex` | Radix sort (binary LSD): rank the values and partition a↔b bit by bit, looking one bit ahead | O(n log n) |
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


## Algorithm choices and justification

### Simple — O(n²) selection
Every step finds the minimum of stack a, rotates it to the top (choosing `ra` or `rra` by shortest distance), pushes it to b, and finally pushes everything back with `pa`. This is a classic selection sort: always n²/2 comparisons and at most ~n rotations per element. We kept it because it is trivially correct and optimal for very small or nearly-sorted stacks — and it serves as the baseline the other strategies are measured against.

### Medium — O(n√n) chunked strategy
Values are first mapped to their ranks (0 to n−1), removing any dependence on the actual values. The stack is then processed in chunks of size √n: elements whose rank falls in the current chunk are pushed to b; the rest are rotated past. Because each chunk contains √n elements, scanning the whole stack costs n × √n rotations in the worst case. Pulling back is done largest-rank-first (`rb`/`rrb` to bring the max to the top of b, then `pa`), which guarantees a sorted reconstruction. We chose √n because it balances the cost of the push phase against the cost of the pull-back phase — the textbook crossover between O(n²) and fully partition-based approaches.

### Complex — O(n log n) optimised binary radix
Values are first mapped to their ranks, then sorted bit by bit, starting from the least significant one. For each bit:

1. **Split a**: each element of a is checked once. Bit 0 → `pb`, bit 1 → `ra`.
2. **Split b on the next bit**: each element of b is checked once. Next bit 1 → `pa`, because the next pass needs it in a. Next bit 0 → `rb`, because the next pass would send it to b anyway.
3. **Last bit**: there is no next bit, so everything left in b is pushed back with `pa`.

The sort stops early if b is empty and a is sorted. Stacks of 3 or 5 elements use dedicated small sorts instead.

A plain radix pushes all of b back after every bit, then pushes some of the same elements to b again. Looking one bit ahead replaces that `pa` + `pb` with a single `rb`. The order built by the earlier bits is preserved, so each pass still acts as a stable partition.

### Adaptive — disorder-driven selection
Before sorting, the program calculates a *disorder* score, representing the percentage of misordered pairs among all possible pairs of elements. Based on this score (from 0 to 1), the adaptive strategy selects the algorithm. This allows the program to use simpler algorithms for nearly sorted inputs while choosing more efficient algorithms for highly disordered inputs. The approach follows the idea behind hybrid sorting algorithms, which adapt their strategy according to the characteristics of the input. This is the default behavior when no strategy flag is provided.


#### Thresholds and rationale

The three ranges and the complexity target of each one are set by the subject (section VI.3.3). We map each range to our strategy of that class.

| Disorder | Method | Operations (upper bound) | Why it fits |
|----------|--------|--------------------------|-------------|
| below 0.2 | Selection (`simple`) | O(n²) | It stops as soon as a is sorted, so a nearly sorted input can finish early |
| 0.2 to below 0.5 | Chunks (`medium`) | O(n√n) | Moving values in √n-sized groups avoids searching the whole stack for one value at a time |
| 0.5 and above | Radix (`complex`) | O(n log n) | Its number of passes depends on the size, not on how shuffled the input is |

#### Time complexity (in push_swap operations)

- **Selection:** each of the n values needs at most about n/2 rotations and one `pb`, then n `pa` bring them back: O(n²).
- **Chunks:** about √n passes of at most n operations push everything to b. On the way back, each maximum is within about √n moves of one end of b: O(n√n).
- **Radix:** there are about log₂(n) passes. Each one does one operation per element of a, then at most one per element of b, so at most 2n operations: O(n log n).

Computing the disorder and the ranks takes O(n²) comparisons, but produces no push_swap operations.

### Space complexity

All four strategies use O(n) space: stacks a and b hold n nodes in total. Each rank is stored inside its node, so no extra array is needed and the additional working memory while sorting is O(1).


## Contributions

- **kbaaalla**: stack operations (`operations/`), the medium/chunked strategy, the adaptive selector, disorder computation and benchmark output (`disorder/`), the bonus `checker` program (GNL-based), `Makefile` and project scaffolding, and the shared header.
- **olgarh**: argument parsing and validation (`parsing/` — split, atoi with overflow check, duplicate detection), the simple and complex (radix) strategies, `main.c` dispatch and cleanup, and norm compliance passes over the codebase.

Both contributors reviewed and debugged all parts together, and each can explain and defend the full codebase.

## Resources

- **42 Documentation** — Official `push_swap` subject PDF and project requirements.
- **Sorting Algorithms** — References for understanding the algorithms used in this project:
  - [Selection Sort — GeeksforGeeks](https://www.geeksforgeeks.org/dsa/selection-sort-algorithm-2/)
  - [Radix Sort — GeeksforGeeks](https://www.geeksforgeeks.org/dsa/radix-sort/)
- **Push_swap Algorithms** — [Chunk-based sorting strategies and algorithm trade-offs](https://medium.com/@hamzaofficer2/the-3-algorithms-of-the-push-swap-project-42-1337-8d56781d4f79)
- **42 Previous Projects** — Our own implementations of `get_next_line` and `ft_printf`, reused in this project.
- **AI Assistance** — AI was used as a supporting tool during development to simulate algorithms, understand their behavior, and clarify theoretical concepts related to sorting algorithms and their complexity.