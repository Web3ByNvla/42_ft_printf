*This project has been created as part of the 42 curriculum by gunovell.*

# ft_printf

## Description

**ft_printf** is a C reimplementation of the libc `printf` function. The project is built as a static library, `libftprintf.a`, which can be linked to any program.

**Goal:** understand how variadic functions work, learn to use `<stdarg.h>`, and build a small, clean, modular library that complies with the 42 Norm, without using `printf` or any other libc formatting function. Only `write` is used to produce output.

### Overview

The prototype is identical to the standard one:

```c
int ft_printf(const char *format, ...);
```

The function walks through the `format` string, copies ordinary characters to standard output, and replaces each `%<specifier>` sequence with the value of the matching argument. It returns the **number of characters written**, or `-1` on error.

### Supported conversions

| Specifier | Argument type | Output |
|:---:|---|---|
| `%c` | `int` (converted to `char`) | a single character |
| `%s` | `char *` | a string (`(null)` if the pointer is `NULL`) |
| `%p` | `void *` | address in hexadecimal prefixed with `0x` (`(nil)` if `NULL`) |
| `%d` | `int` | signed decimal integer |
| `%i` | `int` | signed decimal integer |
| `%u` | `unsigned int` | unsigned decimal integer |
| `%x` | `unsigned int` | lowercase hexadecimal |
| `%X` | `unsigned int` | uppercase hexadecimal |
| `%%` | — | the `%` character |

The bonus features (flags `-0.# +`, field width, precision) are not implemented.

### Repository structure

```
.
├── Makefile
├── README.md
├── includes/
│   └── ft_printf.h       # prototypes
├── ft_printf.c           # entry point, format parsing, dispatch
├── base_assets.c         # base-16 conversions (%x, %X, %p)
└── string_assets.c       # output of characters, strings and decimal integers
```

## Instructions

### Compilation

The project is compiled with `cc` and the flags `-Wall -Wextra -Werror`.

```bash
make        # builds libftprintf.a
make clean  # removes object files
make fclean # removes object files and the library
make re     # full rebuild
```

### Usage

Include the header, then link the library to your program:

```c
// main.c
#include "ft_printf.h"

int main(void)
{
	int ret;

	ret = ft_printf("Hello %s! %d + %d = %i\n", "42", 40, 2, 42);
	ft_printf("hex: %x | HEX: %X | ptr: %p | unsigned: %u | %%\n",
		255, 255, &ret, 4294967295u);
	ft_printf("characters written: %d\n", ret);
	return (0);
}
```

```bash
make
cc -Wall -Wextra -Werror -Iincludes main.c -L. -lftprintf -o test
./test
```

Expected output (the address will vary):

```
Hello 42! 40 + 2 = 42
hex: ff | HEX: FF | ptr: 0x7ffe... | unsigned: 4294967295 | %
characters written: 25
```

### Specific behaviours

- `ft_printf(NULL)` returns `-1`.
- An unknown specifier makes the function return `-1`.
- `%s` with a `NULL` pointer prints `(null)`; `%p` with a `NULL` pointer prints `(nil)`, like glibc.
- `INT_MIN` is handled correctly (see the technical section).

## Technical choices: algorithm and data structures

### Algorithm overview

The algorithm is a **linear scan** of the format string, with a **dispatch** on the character following each `%`:

```
for each character c of format:
    if c == '%' and another character follows:
        count += convert(format[i + 1], arguments)
        i += 2
    else:
        count += write(c)
        i += 1
return count
```

The time complexity is **O(n + s)**, where *n* is the length of the format and *s* the total number of characters produced by the conversions. Extra memory is O(1), since no dynamic allocation is performed.

### Variable arguments: `va_list` passed by pointer

Arguments are retrieved with `va_start`, `va_arg` and `va_end`. The `va_list` is passed to helper functions **by pointer** (`va_list *`). Each call to `va_arg` advances the internal state of the list; if it were passed by value, only the copy would advance and the original would not, so the following arguments would be read from the wrong position (undefined behaviour according to the C standard). Passing the address guarantees that `ft_printf` and its helpers share the same reading position.

### Dispatch: an `if / else if` chain

The `get_specifier` function maps each specifier to the matching conversion function. An `if` chain was preferred over a `switch` or a table of function pointers for three reasons:

- `switch` is forbidden by the 42 Norm.
- With only 9 conversions, the cost of the chain is negligible and it stays very readable.
- The behaviour of each branch is visible at a glance, which makes debugging and peer review easier.

### Number conversion: recursion on digits

Integers are printed **without any intermediate buffer and without `malloc`**, using recursion: for a number `n` in base `b`, we first print `n / b` (if `n >= b`), then the digit `n % b`. Digits therefore come out in natural order (most significant first), with no need to reverse a string.

- **Decimal (`%d`, `%i`, `%u`)**: base 10, through `ft_putnbr_fd` and `ft_u_putnbr_fd`. For `%d`, the value is first converted to `long` before negating a negative number. This avoids the overflow of `-INT_MIN` and allows `-2147483648` to be printed correctly.
- **Hexadecimal (`%x`, `%X`, `%p`)**: base 16, through `ft_putnbr_base`. The symbol table is a simple constant string (`"0123456789abcdef"` or `"0123456789ABCDEF"`), indexed by `nbr % 16`. The parameter is an `unsigned long`, to cover both the `unsigned int` of `%x` and the 64-bit addresses of `%p`.
- **Pointers (`%p`)**: the address is converted to `unsigned long`, prefixed with `0x`, then printed in lowercase base 16.

The recursion depth stays very small: at most 10 levels in decimal for an `int`/`unsigned int`, and 16 levels in hexadecimal for a 64-bit address. There is therefore no risk of stack overflow.

### Byte counting and error propagation

Each output function **returns the number of bytes written**, or `-1` if `write` fails. Recursive functions add up the return values of their calls and immediately propagate `-1` as soon as an error occurs. `ft_printf` accumulates these values to provide the total expected by the caller, as `printf` does.

### Why no buffer?

Each character is written directly with `write`. A buffer would reduce the number of system calls and improve performance, but it would add global state or a structure to manage, as well as flushing issues in case of error. For this project, simplicity, the absence of dynamic allocation and memory safety were favoured.

### Code organisation

The code is split by responsibility:

- `ft_printf.c`: format parsing and dispatch.
- `string_assets.c`: output of characters, strings and decimal integers (`ft_putchar_fd`, `ft_putstr_fd`, `ft_putnbr_fd`, `ft_u_putnbr_fd`).
- `base_assets.c`: hexadecimal and pointer conversions (`ft_putnbr_base`, `pointer`).

Each function has a single task and respects the Norm constraints (function length, number of parameters, etc.). The Makefile does not relink needlessly and rebuilds object files when the header changes.

## Resources

### Documentation and classic references

- `man 3 printf`: specification of `printf` behaviour and its conversions.
- `man 3 stdarg`: how `va_list`, `va_start`, `va_arg` and `va_end` work.
- `man 2 write`: the system call used for output.
- [GNU C Library documentation — Variadic Functions](https://www.gnu.org/software/libc/manual/html_node/Variadic-Functions.html)
- [GNU C Library documentation — Formatted Output](https://www.gnu.org/software/libc/manual/html_node/Formatted-Output.html)
- [cppreference — `printf`](https://en.cppreference.com/w/c/io/fprintf)
- [cppreference — Variadic arguments](https://en.cppreference.com/w/c/variadic)
- [ft_printf guide — 42 Docs (Harm Smits)](https://harm-smits.github.io/42docs/projects/ft_printf)
- [The 42 Norm (norminette)](https://github.com/42School/norminette)

### Use of AI

- **Learning and understanding (teacher mode):** AI was used only as a tutor, to help understand concepts related to the project (for example how variadic functions and `va_list` work). **No code was generated by AI**: all the code in this project was written by me.
- **README:** this README was written with the help of Claude (Anthropic), based on the project's source code (description, instructions, justification of technical choices, list of resources).

All AI-assisted content was reviewed and understood before being included in the project.
