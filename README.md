# libft

## About

**libft** is a project from the 42 school curriculum. The goal is to recreate several standard C library functions and develop a personal C library that can be reused in future projects.

This project helps me understand memory management, pointers, strings, linked lists, and the behavior of standard C functions.

## Functions

### Part 1 — Libc functions

- Character checks: `ft_isalpha`, `ft_isdigit`, `ft_isalnum`, `ft_isascii`, `ft_isprint`
- String length: `ft_strlen`
- Memory operations: `ft_memset`, `ft_bzero`, `ft_memcpy`, `ft_memmove`, `ft_memchr`, `ft_memcmp`
- String operations: `ft_strlcpy`, `ft_strlcat`, `ft_strchr`, `ft_strrchr`, `ft_strncmp`, `ft_strnstr`, `ft_strdup`
- Character conversion: `ft_toupper`, `ft_tolower`
- Conversion: `ft_atoi`

### Part 2 — Additional functions

- Memory allocation: `ft_calloc`
- String manipulation: `ft_substr`, `ft_strjoin`, `ft_strtrim`, `ft_split`, `ft_itoa`, `ft_strmapi`, `ft_striteri`
- File descriptor output: `ft_putchar_fd`, `ft_putstr_fd`, `ft_putendl_fd`, `ft_putnbr_fd`

### Part 3 — Linked lists

- `ft_lstnew`
- `ft_lstadd_front`
- `ft_lstsize`
- `ft_lstlast`
- `ft_lstadd_back`
- `ft_lstdelone`
- `ft_lstclear`
- `ft_lstiter`
- `ft_lstmap`

## Compilation

Compile the library using:

```bash
make
```

This creates the static library `libft.a`.

Other Makefile commands:

```bash
make clean   # Remove object files
make fclean  # Remove object files and libft.a
make re      # Rebuild everything
```

## Usage

Include `libft.h` in your C source file and link the library when compiling your program.

Example:

```c
#include "libft.h"

int main(void)
{
    ft_putstr_fd("Hello, libft!\n", 1);
    return (0);
}
```

Compile the example from the directory containing `libft.a`:

```bash
cc main.c -L. -lft -o program
```

Run it:

```bash
./program
```

## Author

**wboulazz**

1337 School — libft project
