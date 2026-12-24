*This project has been created as part of the 42 curriculum by kbaaalla.*

# ft_printf

## Description

**ft_printf** is a 42 / 1337 project whose goal is to recode the `printf()` function of the C standard library. The result is a static library, `libftprintf.a`, that exposes one function:

```c
int ft_printf(const char *format, ...);
```

Like the original, it reads a format string, replaces each conversion specifier with the matching argument, writes the result to the standard output with `write`, and returns the number of characters printed. The buffer management of the original `printf()` is not implemented.

The project trains: variadic functions (`va_list`, `va_start`, `va_arg`, `va_end`), parsing a format string, the `write` system call, signed and unsigned integers, number bases (decimal and hexadecimal), pointers, recursion, static libraries and Makefiles, and the 42 Norm.

### Supported conversions

| Specifier | Output |
|---|---|
| `%c` | A single character |
| `%s` | A string (`(null)` if the pointer is `NULL`) |
| `%p` | A `void *` pointer in hexadecimal, prefixed with `0x` (`(nil)` if the pointer is `NULL`) |
| `%d` | A signed decimal (base 10) number |
| `%i` | A signed integer in base 10 |
| `%u` | An unsigned decimal (base 10) number |
| `%x` | A number in hexadecimal (base 16), lowercase |
| `%X` | A number in hexadecimal (base 16), uppercase |
| `%%` | A percent sign |

### Project files

| File | Content |
|---|---|
| `ft_printf.c` | `ft_printf` (walks the format string) and `checker` (dispatches one conversion) |
| `ft_putchar.c` | Prints one character |
| `ft_putstr.c` | Prints a string, handles `NULL` |
| `ft_putnbr.c` | Prints a signed integer (`%d`, `%i`) |
| `ft_print_unsigned.c` | Prints an unsigned integer in base 10 (`%u`) |
| `ft_puthex.c` | Prints an unsigned number in base 16, lowercase or uppercase (`%x`, `%X`, `%p`) |
| `ft_putptr.c` | Prints a pointer (`%p`) |
| `ft_strlen.c` | Returns the length of a string |
| `ft_printf.h` | Header with the prototypes |
| `Makefile` | Builds `libftprintf.a` |

## Instructions

### Compilation

The library is built with `cc` and the flags `-Wall -Wextra -Werror`, and archived with `ar` into `libftprintf.a` at the root of the repository.

```bash
make          # build libftprintf.a
make clean    # remove object files
make fclean   # remove object files and libftprintf.a
make re       # rebuild everything
```

The Makefile does not relink when nothing has changed.

### Usage

**1. Build the library**

```bash
make
```

**2. Write a program that uses it** (for example `main.c`)

```c
#include "ft_printf.h"

int main(void)
{
	ft_printf("Hello %s, you are %d years old\n", "Sara", 20);
	return (0);
}
```

**3. Compile and run**

```bash
cc main.c -I. -L. -lftprintf -o program
./program
```

What the options mean:

- `-I.` looks for `ft_printf.h` in the current folder
- `-L.` looks for the library in the current folder
- `-lftprintf` links `libftprintf.a`

If the header or the library is in another folder, change the path after `-I` and `-L`.

### Testing

Each conversion is compared with the original `printf()`, checking both the output and the return value. Cases to test:

- `%c`: normal characters, `0`
- `%s`: normal strings, empty string, `NULL`
- `%p`: a normal pointer, `NULL`
- `%d` / `%i`: positive, negative, `0`, `INT_MIN`, `INT_MAX`
- `%u`: `0`, `UINT_MAX`, negative values read as unsigned
- `%x` / `%X`: `0`, large values, negative values read as unsigned
- `%%`: alone, repeated, mixed with other conversions
- Several conversions in the same format string, with text between them

Useful tools:

```bash
norminette
valgrind --leak-check=full ./program
```

## Algorithm and data structure

**Parsing the format string.** `ft_printf` walks the string with a single index. A character that is not `%` is printed directly. When it meets a `%` followed by another character, it hands that character to `checker` and skips both. If the `%` is the last character of the string, there is no conversion letter, so the function stops and returns `-1`. Walking one character at a time means the string is read once, so the cost is linear in its length.

**Dispatching a conversion.** `checker` receives the conversion letter and uses an `if / else if` chain to call the matching function. I chose a chain because there are only nine conversions, it is easy to read, and it fits in the Norm limit of 25 lines. An unknown letter is printed as it is. No struct or array of function pointers is used, so there is no data structure beyond the format string and the variadic list.

**Reading the variadic arguments.** `ft_printf` calls `va_start` once and `va_end` once. The list is passed to `checker` as a pointer (`va_list *`), so that every `va_arg` advances the caller's own list. The type given to `va_arg` matches what the caller passes: `int` for `%c`, `%d` and `%i`, `char *` for `%s`, `unsigned int` for `%u`, `%x` and `%X`, and `void *` for `%p`. `ft_putptr` receives the `void *` and converts it to an `unsigned long`, which is large enough to hold an address on 64-bit systems, before printing it in hexadecimal.

**Printing numbers.** Digits are produced from the last to the first by dividing and taking the remainder, but they must be printed first to last. Each number function calls itself on the number divided by the base *before* printing its own last digit, so the leading digits come out first. Signed numbers are stored in a `long` before the sign is removed, so `INT_MIN` is handled without overflow. `%u` uses an unsigned type, so no sign is ever printed. For `%x` and `%X`, one function prints in base 16 and takes the letter of the conversion to choose between the lowercase and the uppercase digits. `%p` prints `0x` followed by the address in lowercase hexadecimal, and `(nil)` when the pointer is `NULL`, as the GNU C Library does.

**Counting the return value.** Each print function returns the number of characters it wrote, and the recursive ones add the count of the recursive call to their own. `checker` returns the count of one conversion, and `ft_printf` adds everything into one total. Write errors are only partly handled: `ft_puthex` and `ft_putptr` return `-1` when `write` fails, but the other functions and `ft_printf` do not check for it.


## Resources

### References

- [stdarg(3) man page](https://www.mankier.com/3/stdarg)
- [write(2) man page](https://linux.die.net/man/2/write)
- [printf(3) man page](https://man7.org/linux/man-pages/man3/printf.3.html)
- [GNU C Library manual: Variadic Functions](https://www.gnu.org/software/libc/manual/html_node/Variadic-Functions.html)
- [GNU C Library manual: Other Output Conversions (`%p`, `%s` with `NULL`)](https://www.sourceware.org/glibc/manual/2.25/html_node/Other-Output-Conversions.html)
- [cppreference: variadic arguments](https://en.cppreference.com/w/c/variadic)
- [GNU Make manual](https://www.gnu.org/software/make/manual/make.html)
- [Valgrind quick start](https://valgrind.org/docs/manual/quick-start.html)
- [Norminette](https://github.com/42School/norminette)

### AI usage

AI was used as a learning aid and a reviewer.

- **Concepts:** explanations of variadic functions and `va_list`, the `write` system call, signed and unsigned integers, number bases and recursion. Applied in `ft_printf.c`, `ft_putnbr.c`, `ft_print_unsigned.c` and `ft_puthex.c`.
- **Edge cases:** `NULL` for `%s` and `%p`, `INT_MIN`, `0`, and negative values read as unsigned. Applied in `ft_putstr.c`, `ft_putptr.c` and `ft_putnbr.c`.