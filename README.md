*This project has been created as part of the 42 curriculum by haait-ba.*

# ft_printf

## Description

**ft_printf** is a re-implementation of `printf()` from the libc. The goal is to learn how
**variadic functions** work in C (`va_start`, `va_arg`, `va_end`).

The project builds a static library, **`libftprintf.a`**, that contains:

```c
int ft_printf(const char *format, ...);
```

It writes to the standard output and returns the number of characters printed, or `-1` on error.
The buffer management of the original `printf()` is not implemented.

Supported conversions: `%c` `%s` `%p` `%d` `%i` `%u` `%x` `%X` `%%`.

### Project UML

<img width="1185" height="722" alt="image" src="https://github.com/user-attachments/assets/ba615a6d-bda9-48ea-a44c-ed5d178387ee" />

## Instructions

```bash
make        # build libftprintf.a (libft is built and included)
make clean  # remove object files
make fclean # remove object files and libraries
make re     # fclean + all
```

Usage:

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("Hello %s %d %x %p %%\n", "42", -42, 255, (void *)0);
    return (0);
}
```

```bash
cc -Wall -Wextra -Werror main.c libftprintf.a -o test
./test
```

## Algorithm and data structure

**Algorithm.** The format string is read once, character by character:

- a normal character is printed with `write()`;
- on `%`, `ft_format()` reads the next argument with `va_arg` and calls the right function;
- every function returns the number of characters printed, and `ft_printf` adds them up;
- if a `write()` fails, `-1` is returned and `ft_printf` stops and returns `-1`.

`%u`, `%x`, `%X` and `%p` use one function, `ft_putnbr_base()`: the digits are found with `n % base_len`,
stored in an array, then written backwards. Only the base string changes
(`"0123456789"`, `"0123456789abcdef"`, `"0123456789ABCDEF"`). `ft_putptr()` prints `0x` then
calls it. `ft_putnbr()` (for `%d` and `%i`) has its own loop: it prints the `-` sign, then the
digits in base 10, using a `long` so that `INT_MIN` can be negated without overflow.

**Data structure.** A `va_list` passed by address to `ft_format()`, and a local array to
reverse the digits: `tab[64]` in `ft_putnbr_base()` (64 digits is the maximum in base 2) and
`tab[20]` in `ft_putnbr()` (20 digits is the maximum in base 10).

**Justification.** One pass and no `malloc`: simple, fast, and no memory leaks. One base
function for `%u`, `%x`, `%X` and `%p` avoids duplicated code, and adding a conversion is just one line
in `ft_format()`.

## Resources

- `man 3 printf`, `man 3 stdarg`, `man 2 write`
- [cppreference — Variadic functions](https://en.cppreference.com/w/c/variadic)

**AI usage:** AI was used only to help design the UML diagram of the project. The code was
written by me.
