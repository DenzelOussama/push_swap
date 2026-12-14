# push_swap — parsing documentation

This file explains how the argument parsing works, so the code in
`parsing_finally.c` can be read without guessing. It covers what is accepted,
what is rejected, why each function exists, and what is still open.

---

## 1. What the parser does

Input: `argv` (flags + numbers).
Output: a doubly linked list of the numbers in the same order as the arguments
(first argument = top of stack a), plus the chosen options stored in
`t_hold_list`.

On any invalid input, `parsing()` returns `NULL`.

---

## 2. Data structures (`libpushswap.h`)

```c
typedef struct s_list {          // t_stack: one node = one number
    struct s_list *next;
    int            number;
    struct s_list *prev;
} t_stack;

typedef struct s_hold_list {     // t_hold_list: the "holder"
    t_stack *start;              // first node (top of stack a)
    char    *algo_flag;          // "--simple", "--complex", ... or "" if none
    int      is_bench;           // 1 if --bench was given
    size_t   size;               // number of nodes
    t_stack *tail;               // last node
} t_hold_list;
```

- `algo_flag` is allocated with 11 bytes in `main`: `"--adaptive"` is 10
  characters plus the `'\0'`. With 10 bytes it overflows by one.
- `tail` and `size` are only set at the very end of a successful parse.

---

## 3. Flow

```
main
 └─ parsing(argc, argv, &head)
     ├─ ft_check_flag          reads the flags at argv[1], argv[2]
     │   └─ ft_compare_flag    matches a flag (table from ft_fill_flags)
     ├─ for each remaining arg:
     │   └─ ft_parse_arg       one argv entry (can hold several numbers)
     │       ├─ ft_normalize_spaces   \t \n \v \f \r  ->  ' '
     │       ├─ ft_split(arg, ' ')
     │       ├─ zero tokens?           -> error
     │       └─ for each token:
     │           └─ ft_add_token
     │               ├─ ft_check_number      format check
     │               ├─ ft_newatoi           string -> number
     │               ├─ range check          must fit in an int
     │               ├─ ft_check_duplicate   no duplicates
     │               └─ ft_lstnew + ft_lstadd_back
     ├─ fewer than 2 numbers in total -> error
     └─ set tail and size, return head
```

---

## 4. Flags

Only `argv[1]` and `argv[2]` are looked at as flags. A flag anywhere else is
treated as a number, so it fails in `ft_check_number` and the result is an
error.

Known flags: `--simple`, `--complex`, `--medium`, `--adaptive`, `--bench`.

| Input                         | Result | Why |
|-------------------------------|--------|-----|
| `--simple 1 2`                | OK     | one algo flag |
| `--bench 1 2`                 | OK     | `is_bench = 1`, `algo_flag = ""` |
| `--bench --simple 1 2`        | OK     | `--bench` first, then one algo flag |
| `--simple --bench 1 2`        | Error  | `--bench` must come first (our rule) |
| `--bench --bench 1 2`         | Error  | same flag twice |
| `--simple --simple 1 2`       | Error  | same flag twice |
| `--simple --complex 1 2`      | Error  | two algo flags |
| `1 2 --simple`                | Error  | flag after numbers is read as a number |
| `--foo 1 2`, `--SIMPLE 1 2`   | Error  | not a known flag, read as a number |

Functions:

- **`ft_fill_flags`** — fills the table of the 5 flag names, one element per
  line. It exists because the Norm forbids initializing an array on its
  declaration line (`char *flags[] = {...};` gives `DECL_ASSIGN_LINE`).
- **`ft_compare_flag`** — checks if a string is one of the 5 flags. If it is
  an algo flag, it copies it into `algo_flag`. The table order matters:
  `--bench` is index 3, hence `a != 3`. It must not overwrite the algo, it
  only resets `algo_flag` to `""`. Do not reorder the table without changing
  that `3`.
- **`ft_check_flag_order`** — used when two flags are present. Valid only if
  the first is `--bench` and the second is not.
- **`ft_check_flag`** — loops over `argv[1]` and `argv[2]` and advances `*i`
  past the flags. `*i == 3` means two flags were found. A single `--bench`
  sets `is_bench`.

---

## 5. Number validation

### `ft_check_number` (format)

Accepted: optional `-`, then at least one digit.

| Token   | Result | Why |
|---------|--------|-----|
| `42`, `-42`, `007`, `-0` | OK | digits only |
| `-`     | Error  | `ft_newatoi("-")` would return 0, so it is rejected explicitly |
| `+5`    | Error  | `+` is not accepted (our choice) |
| `--5`, `5-`, `1-2`, `-+5` | Error | sign in the wrong place |
| `1a`, `0x10`, `1e5`, `1.5` | Error | non digit character |

### `ft_newatoi` (string to number, overflow-safe)

Returns a `ssize_t` (64 bits). The danger: a huge input like
`18446744073709551617` wraps around in 64 bits and comes back as `1`, which
would pass the range check.

Fix: after each digit, if `result > 2147483648`, stop and return
`2147483649 * sign`. This value is clearly outside the int range, and
`result` never grows enough to wrap.

- `2147483648` is the largest magnitude that can still be valid, because
  `-2147483648` is a legal int.
- `2147483648` itself is returned as is and rejected by the range check below.

### Range check (in `ft_add_token`)

```c
if (number > 2147483647 || number < -2147483648)
    return (0);
```

It uses the real int bounds, not the `2147483649` sentinel. Checking only the
sentinel is a bug: `2147483648` would pass and be truncated to `-2147483648`
by `ft_lstnew(int)`.

### Duplicates

`ft_check_duplicate` walks the list and compares values, so `-0 0`, `007 7`
and duplicates across different arguments (`"1 2" 3 "2 4"`) are all caught.

---

## 6. Argument handling

### `ft_normalize_spaces`

`ft_split` only takes one separator (`' '`). Before splitting, every
`\t \n \v \f \r` in the argument is replaced by a space, so `"1\t2"` behaves
like `"1 2"`. It modifies `argv` in place.

### `ft_parse_arg`

One `argv` entry may hold several numbers (`"1 2 3"`).

- If the entry has **zero tokens** (`""`, `"   "`, only tabs), it is an error.
  `ft_split` returns an empty array for it, so without this check the argument
  would be silently ignored.
- The split array is freed on every path (success and error).

### `parsing`

After all arguments are read, fewer than 2 numbers is an error. Then `tail`
and `size` are set.

---

## 7. Helper files

| File | Notes |
|------|-------|
| `ft_strcmp.c` | Returns `-1` if either pointer is `NULL`. This matters: with few arguments, `ft_check_flag` reads `argv[1]` / `argv[2]` which can be `NULL`, and `-1` safely means "not equal". |
| `ft_split.c`, `ft_substr.c` | Standard libft versions. Consecutive separators produce no empty strings. |
| `ft_lstnew.c` | Allocates a node, `next` and `prev` set to `NULL`. Returns `NULL` if `malloc` fails. |
| `ft_lstadd_back.c` | Sets `new->prev` **before** `last->next = new`. The order matters: the other way around makes `ft_lstlast` walk into the new node. |
| `ft_lstlast.c`, `ft_lstsize.c` | Standard. |

---

## 8. Examples

| Command | Result |
|---------|--------|
| `./a.out 3 2 1` | list `3 2 1`, `prev` reads `1 2 3` |
| `./a.out "  1   2  "` | list `1 2` |
| `./a.out "1 2" "3 4"` | list `1 2 3 4` |
| `./a.out 2147483647 -2147483648` | OK (exact int bounds) |
| `./a.out 2147483648 1` | Error |
| `./a.out 18446744073709551617 5` | Error (no wraparound) |
| `./a.out "1 2" ""` | Error (empty argument) |
| `./a.out 1 2 2` | Error (duplicate) |
| `./a.out 1 a 2` | Error |
| `./a.out 5` | Error (see section 10) |

---

## 9. How it was tested

- 840 cases: over a hundred hand-written edge cases, the rest random (mixed spacing,
  tabs and newlines, leading zeros, int bounds, 64-bit overflow values, flag
  combinations, empty arguments inserted at random positions, and lists of
  5000 numbers).
- Every result is compared against an independent reference implementation:
  accept/reject, the order of the list, the `prev` list (must be the exact
  reverse), `is_bench`, and `algo_flag`.
- Built with `-Wall -Wextra -Werror`, and run under AddressSanitizer and
  UBSan: no hits.
- Leak check: no leaks coming from `ft_split` or `ft_substr`.
- Norminette (pip version): the only errors are `TOO_MANY_FUNCS` and the length
  of the test `main`. No other Norm error in this file.
- Not done: a full valgrind run.

---

## 10. Open points

The code is correct for the rules above, but these points differ from the
subject (pages 14-16) or are not decided yet:

- **No arguments:** the subject says print nothing. Currently an error.
- **A single number:** valid and already sorted according to the subject, so
  nothing should be printed. Currently an error because of `count < 2`.
- **Error output:** must be `Error\n` on **stderr**. `main` currently prints it
  on stdout.
- **Default algorithm:** `--adaptive` when no selector is given. Currently
  `algo_flag` stays `""`.
- **`--bench` position:** our rule is "first only". The subject does not force
  it.
- **Memory:** the list and `head` are never freed in `main`, and the nodes
  already added are not freed when `parsing` fails.
- **Norm:** the file has 12 functions and the limit is 5 per file, so it has to
  be split (for example: flags, number checks, argument handling, `parsing`).
  The test `main` is also over 25 lines, but it will be replaced by the real
  one.
- **`main` in this file** is a test harness that prints the list. It is not the
  real `main` of `push_swap`.
