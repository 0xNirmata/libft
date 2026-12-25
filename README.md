# libft

English | [Français](README.fr.md)

A C static library, `libft.a`, that reimplements a set of standard C library functions and adds helpers for strings and output.

## Context

This is a project from the 42 curriculum. Every public function has the `ft_` prefix and is declared in `libft.h`.

## How it works

Each function lives in its own `.c` file. The Makefile compiles them and archives the objects into `libft.a`.

| Group                       | Functions                                                                                        |
| --------------------------- | ------------------------------------------------------------------------------------------------ |
| Characters                  | `ft_isalpha`, `ft_isdigit`, `ft_isalnum`, `ft_isascii`, `ft_isprint`, `ft_toupper`, `ft_tolower` |
| Memory                      | `ft_memset`, `ft_bzero`, `ft_memcpy`, `ft_memmove`, `ft_memchr`, `ft_memcmp`, `ft_calloc`        |
| Strings                     | `ft_strlen`, `ft_strlcpy`, `ft_strlcat`, `ft_strchr`, `ft_strrchr`, `ft_strncmp`, `ft_strnstr`   |
| Conversion                  | `ft_atoi`, `ft_itoa`                                                                             |
| New strings                 | `ft_strdup`, `ft_substr`, `ft_strjoin`, `ft_strtrim`, `ft_split`, `ft_strmapi`                   |
| Callback in place           | `ft_striteri`                                                                                    |
| Output to a file descriptor | `ft_putchar_fd`, `ft_putstr_fd`, `ft_putendl_fd`, `ft_putnbr_fd`                                 |

- `ft_memmove` copies from the end when the destination is above the source, so overlapping areas are not overwritten before they are read.
- `ft_split` counts the words, allocates the array, then copies each word. If one allocation fails, it frees what it has already allocated.
- `ft_itoa` counts the digits, allocates the string and fills it from the end. It works on a `long`, so the smallest `int` can be negated.
- `ft_putnbr_fd` prints the digits by recursion and handles the smallest `int` as a separate case.

Strings and arrays returned by the functions that allocate are freed by the caller.

## Dependencies

- A C compiler available as `cc`
- `make`
- `ar`

## Build and usage

```sh
make
```

`make clean` removes the object files, `make fclean` also removes `libft.a`, and `make re` rebuilds from scratch.

To use the library, save this program as `example.c` at the root of the repository. It splits a sentence into words, then converts a string to an integer.

```c
#include "libft.h"

int main(void)
{
    char    **words;
    size_t  i;

    words = ft_split("  split   this line ", ' ');
    if (!words)
        return (1);
    i = 0;
    while (words[i])
    {
        ft_putendl_fd(words[i], 1);
        free(words[i++]);
    }
    free(words);
    ft_putnbr_fd(ft_atoi("  -42abc"), 1);
    ft_putchar_fd('\n', 1);
    return (0);
}
```

Compile it against the library and run it.

```sh
cc -Wall -Wextra -Werror -I . example.c libft.a -o example
./example
```

It prints:

```text
split
this
line
-42
```
