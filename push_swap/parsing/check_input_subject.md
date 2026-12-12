# Subject: check_input

| | |
|---|---|
| Turn-in file | `check_input.c` |
| Allowed functions | `write`, `malloc`, `free` |
| Forbidden | `printf`, `atoi`, `strtol`, `split` from libs |

## Goal

Write a program that validates its arguments, like the parsing step of push_swap. It prints nothing if valid, and `Error\n` on stderr if not.

## Prototype

```c
int check_input(int argc, char **argv);
```

Returns `0` if valid, `1` if not. `main` calls it and returns its value.

## Rules

- Arguments can be:
  - separate numbers: `2421 121 2 1`
  - one string holding numbers: `"27832 23782792 38 22832"`
  - a mix of both: `32352 235235 "71 12 13" 90 7`
- A number is an optional `+` or `-`, then digits only. `--2352326` is an error.
- A number must fit in an `int`. Overflow is an error, and you can't use a `long` to check it.
- Duplicates are an error. `+1` and `1` are the same number.
- Flags start with `--`. The valid ones are `--simple`, `--medium`, `--complex`, `--adaptive`, `--bench`.
  - Flags are only valid before the numbers. A flag in the middle or at the end is an error.
  - At most one algorithm flag (`simple`, `medium`, `complex`, `adaptive`).
  - `--bench` can be combined with one algorithm flag, but it must come first.
  - Same flag twice is an error.
- No numbers at all (empty, or only spaces) is an error. Flags alone are an error.

## Examples

| Input | Result |
|---|---|
| `./a.out 3 2 1` | 0 |
| `./a.out "3 2" 1` | 0 |
| `./a.out --bench --simple 3 2 1` | 0 |
| `./a.out --adaptive 5 "4 3"` | 0 |
| `./a.out --simple --adaptive 1 2` | Error |
| `./a.out --simple --bench 1 2` | Error |
| `./a.out 1 --simple 2` | Error |
| `./a.out 1 2 2` | Error |
| `./a.out 1 +1` | Error |
| `./a.out 2147483648` | Error |
| `./a.out -2147483648` | 0 |
| `./a.out 1 a 2` | Error |
| `./a.out "1 --2"` | Error |
| `./a.out "  "` | Error |
| `./a.out` | Error |

## Bonus ideas

- Accept tabs as separators too.
- Leaks: `valgrind` must report 0 leaks, including on error paths.

Want a few more tricky test cases, or a hint on how to structure the functions without the code?
