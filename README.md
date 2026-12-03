*This project has been created as part of the 42 curriculum by haait-ba.*

<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:060b12,100:00babc&height=200&section=header&text=ft_printf&fontSize=64&fontColor=ffffff&animation=fadeIn&fontAlignY=36&desc=Because%20ft_putnbr()%20and%20ft_putstr()%20aren%27t%20enough&descAlignY=58&descSize=16" alt="ft_printf" />

<img src="https://img.shields.io/badge/42-Circle%201-00BABC?style=for-the-badge&logo=42&logoColor=white" alt="42 Circle 1" />
<img src="https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white" alt="C" />
<img src="https://img.shields.io/badge/Norminette-OK-success?style=for-the-badge" alt="Norminette OK" />
<img src="https://img.shields.io/badge/variadic-va__arg-060b12?style=for-the-badge" alt="variadic" />

</div>

---

## Description

**ft_printf** is a re-implementation of the `printf()` function from the C standard library (libc).
The goal of the project is to learn how **variadic functions** work in C (`va_start`, `va_arg`,
`va_copy`, `va_end`) and to write well-structured, extensible code.

The result is a static library, **`libftprintf.a`**, that exposes the function:

```c
int ft_printf(const char *format, ...);
```

Like the original, `ft_printf` writes the formatted output to the standard output and returns the
total number of characters printed. As required by the subject, the buffer management of the
original `printf()` is **not** implemented: each character is written directly with `write()`.

### Supported conversions

| Conversion | Description                                              |
|:----------:|----------------------------------------------------------|
| `%c`       | Prints a single character                                |
| `%s`       | Prints a string (`(null)` if the pointer is `NULL`)      |
| `%p`       | Prints a `void *` pointer in hexadecimal (`0x...`)       |
| `%d`       | Prints a signed decimal (base 10) number                 |
| `%i`       | Prints a signed integer in base 10                       |
| `%u`       | Prints an unsigned decimal (base 10) number              |
| `%x`       | Prints a number in lowercase hexadecimal (base 16)       |
| `%X`       | Prints a number in uppercase hexadecimal (base 16)       |
| `%%`       | Prints a percent sign                                    |

### Project structure

```
ft_printf/
├── Makefile
├── ft_printf.h          # header: prototypes + includes (stdarg.h, unistd.h, libft.h)
├── ft_printf.c          # ft_printf() main loop + ft_format() dispatcher
├── print_chars.c        # ft_print_char(), ft_print_str()
├── print_nbrs.c         # ft_putnbr(), ft_putnbr_base(), ft_putptr()
└── libft/               # my libft (sources + its own Makefile)
```

### Project UML

<img width="1049" height="675" alt="image" src="https://github.com/user-attachments/assets/bccb33bb-a288-4dee-8127-77f33cd44772" />

## Instructions

### Compilation

The project is compiled with `cc` and the flags `-Wall -Wextra -Werror`.
The Makefile first builds `libft` using its own Makefile, then copies `libft.a` into
`libftprintf.a` (at the root of the repository) and adds the ft_printf objects to it with `ar`,
so the final library is self-contained.

```bash
make        # build libftprintf.a
make clean  # remove object files (ft_printf and libft)
make fclean # clean + remove libftprintf.a and libft/libft.a
make re     # fclean + all
```

### Usage

Include the header and link the library when compiling your program:

```c
#include "ft_printf.h"

int main(void)
{
    int len;

    len = ft_printf("Hello %s! char=%c int=%d hex=%x ptr=%p %%\n",
                    "42", 'A', -42, 255, (void *)&len);
    ft_printf("printed %d characters\n", len);
    return (0);
}
```

```bash
cc -Wall -Wextra -Werror main.c libftprintf.a -o test
./test
```

To check the behaviour, the output and the return value can be compared with the
original `printf()` on the same format string and arguments.

## Algorithm and data structure

### Algorithm

`ft_printf` uses a simple **single-pass parsing** of the format string:

1. `va_start` initialises the argument list (`va_list`).
2. The format string is read character by character with an index `i`:
   - if the character is **not** `%`, it is printed as is and the counter is incremented;
   - if the character is `%` followed by another character, the index moves to the next
     character (the conversion specifier) and `ft_format()` is called.
3. `ft_format()` is a **dispatcher**: depending on the specifier (`c s p d i u x X %`) it
   fetches the next argument with `va_arg` using the correct type and calls the matching
   printing function. Each printing function returns the number of characters it wrote.
4. The returned values are added to `count` with the small helper `ft_add(count, ret)`, and at
   the end `va_end` is called and `count` is returned (same return value as the real `printf`).
5. **Error handling:** if any `write()` fails (for example when the standard output is closed
   or full), the printing function returns `-1`. `ft_add` then returns `-1`, the loop stops
   (`while (format[i] && count != -1)`), `va_end` is called and `ft_printf` returns `-1`,
   exactly like the original `printf`. A `NULL` format also returns `-1`.
   No function of the project is recursive: everything is done with simple `while` loops.

**Number conversion.** All numeric conversions rely on one generic function,
`ft_putnbr_base(unsigned long n, char *base)`:

- the digits are obtained with repeated `n % base_len` / `n / base_len`;
- since this produces the digits from right to left, they are stored in a small local array
  and then written **backwards** with a `while` loop (each `write()` is checked);
- the base is simply a string: `"0123456789"` for `%u`, `"0123456789abcdef"` for `%x` and
  `%p`, `"0123456789ABCDEF"` for `%X`.

`ft_putnbr(long n)` handles the signed cases (`%d`, `%i`) with its own loop: it writes the `-`
sign, then stores the digits (`n % 10 + '0'`) in a local array and writes them backwards. It
works on a `long`, so `INT_MIN` can be negated without overflow. `ft_putptr()` prints `0x` followed by the
address in lowercase hexadecimal (or `(nil)` for a `NULL` pointer, like glibc).

### Data structure

- **`va_list`**: the only "dynamic" data structure needed. It is passed **by address**
  (`va_list *`) to `ft_format()` so that every call to `va_arg` advances the same list.
- **A fixed-size local `char` array** used as a stack to reverse the digits of a number:
  `tab[64]` in `ft_putnbr_base` (a 64-bit value needs at most 64 digits in base 2) and
  `tab[20]` in `ft_putnbr` (a 64-bit value needs at most 20 digits in base 10).
- **Base strings** (`"0123456789abcdef"`, ...) used as lookup tables: `base[n % len]` gives the
  digit directly.

### Justification

- **One pass, no extra memory:** the format string is read only once (O(n) in its length),
  and no `malloc` is used, so there is no risk of memory leaks and no buffer to manage
  (the subject explicitly forbids reproducing `printf`'s buffer).
- **Dispatcher function:** separating the parsing (`ft_printf`) from the conversion handling
  (`ft_format`) keeps each function short (Norm) and makes the code **extensible**: adding a
  new conversion only means adding one line in `ft_format()` and, if needed, one printing
  function.
- **A single generic base function:** `%u`, `%x`, `%X` and `%p` share the same code; only the
  base string changes. This avoids code duplication and bugs.
- **Counting the return values:** every helper returns how many characters it printed (or `-1`
  on error), so the final return value of `ft_printf` is just their sum, and an error is
  detected right away.
- **No recursion:** numbers are converted with loops and a local array instead of recursive
  calls, so the behaviour is simple to follow and the stack usage is constant.

## Resources

### References

- `man 3 printf` — behaviour and return value of the original function
- `man 3 stdarg` — `va_start`, `va_arg`, `va_copy`, `va_end`
- `man 2 write`
- [cppreference — printf](https://en.cppreference.com/w/c/io/fprintf)
- [cppreference — Variadic functions](https://en.cppreference.com/w/c/variadic)
- [GNU C Library — Variadic Functions](https://www.gnu.org/software/libc/manual/html_node/Variadic-Functions.html)
- The 42 Norm (norminette)

### How AI was used

AI was used **only as a modeling and conception tool**: it helped me design and draw the
**UML diagram of the project** (shown above), to visualise the files, the functions and how
they call each other before writing the code.

AI was **not** used to write the code of the project. All the source code, the algorithm and
the tests were written and understood by me.

---

<div align="center">

**Hanane** · haait-ba · 1337

<a href="https://github.com/ItsHaname/Common-Core"><img src="https://img.shields.io/badge/Common%20Core-all%20projects-00BABC?style=for-the-badge&logo=42&logoColor=white" alt="Common Core" /></a>
<a href="https://github.com/ItsHaname/libft"><img src="https://img.shields.io/badge/libft-my%20library-060b12?style=for-the-badge&logo=c&logoColor=white" alt="libft" /></a>
<a href="https://github.com/ItsHaname"><img src="https://img.shields.io/badge/GitHub-ItsHaname-181717?style=for-the-badge&logo=github&logoColor=white" alt="GitHub" /></a>

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:00babc,100:060b12&height=120&section=footer" alt="footer" />

</div>
