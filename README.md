*This project has been created as part of the 42 curriculum by azdursun.*

<div align="center">

# 📚 Libft

**Your very first own C library**

![Language](https://img.shields.io/badge/language-C-00599C?style=flat-square&logo=c&logoColor=white)
![School](https://img.shields.io/badge/42-Istanbul-000000?style=flat-square&logo=42&logoColor=white)
![Norm](https://img.shields.io/badge/norminette-passing-success?style=flat-square)
![Functions](https://img.shields.io/badge/functions-43-blueviolet?style=flat-square)

[Description](#-description) •
[Instructions](#-instructions) •
[Library Reference](#-library-reference) •
[Technical Choices](#-technical-choices) •
[Resources](#-resources)

</div>

---

## 📖 Description

Libft is the first individual project of the 42 curriculum. Its goal is to build a static C library, `libft.a`, that reimplements a set of standard `libc` functions and adds utilities for string manipulation, file descriptor output and linked lists.

The library is a toolkit to be reused and extended in later C projects at 42.

| Part | Scope | Functions |
| :--- | :--- | :---: |
| **1** | Libc reimplementations | 23 |
| **2** | Additional functions | 11 |
| **3** | Linked list operations | 9 |
| | **Total** | **43** |

---

## 🚀 Instructions

### Requirements

- A C compiler available as `cc`
- `make` and `ar`
- A Unix-like system (Linux or macOS)

### Build

```bash
git clone https://github.com/azize-devops/42_Libft.git
cd 42_Libft
make
```

This creates `libft.a` at the root of the repository, compiled with `-Wall -Wextra -Werror`.

| Command | Action |
| :--- | :--- |
| `make` / `make all` | Build the library |
| `make clean` | Remove object files |
| `make fclean` | Remove object files and `libft.a` |
| `make re` | Rebuild from scratch |

### Usage

```c
#include "libft.h"

int	main(void)
{
	char	**words;
	size_t	i;

	words = ft_split("Hello from libft", ' ');
	if (!words)
		return (1);
	i = 0;
	while (words[i])
	{
		ft_putendl_fd(words[i], 1);
		free(words[i]);
		i++;
	}
	free(words);
	return (0);
}
```

```bash
cc -Wall -Wextra -Werror main.c -L. -lft -o my_program
./my_program
```

```text
Hello
from
libft
```

---

## 🧩 Library Reference

### Part 1: Libc Reimplementations

#### Character checks and conversion

| Function | Description |
| :--- | :--- |
| `ft_isalpha` | Checks for an alphabetic character |
| `ft_isdigit` | Checks for a digit (0 to 9) |
| `ft_isalnum` | Checks for an alphanumeric character |
| `ft_isascii` | Checks whether a value fits in the ASCII table |
| `ft_isprint` | Checks for a printable character |
| `ft_toupper` | Converts a letter to uppercase |
| `ft_tolower` | Converts a letter to lowercase |

#### Strings

| Function | Description |
| :--- | :--- |
| `ft_strlen` | Returns the length of a string |
| `ft_strchr` | Finds the first occurrence of a character |
| `ft_strrchr` | Finds the last occurrence of a character |
| `ft_strncmp` | Compares up to `n` characters of two strings |
| `ft_strlcpy` | Size-bounded string copy |
| `ft_strlcat` | Size-bounded string concatenation |
| `ft_strnstr` | Finds a substring within a limited length |
| `ft_atoi` | Converts a string to an `int` |
| `ft_strdup` | Duplicates a string into allocated memory |

#### Memory

| Function | Description |
| :--- | :--- |
| `ft_memset` | Fills memory with a constant byte |
| `ft_bzero` | Fills memory with zeroes |
| `ft_memcpy` | Copies a memory area |
| `ft_memmove` | Copies a memory area, safe for overlapping regions |
| `ft_memchr` | Searches memory for a byte |
| `ft_memcmp` | Compares two memory areas |
| `ft_calloc` | Allocates zero-initialised memory |

### Part 2: Additional Functions

| Function | Description |
| :--- | :--- |
| `ft_substr` | Extracts a substring |
| `ft_strjoin` | Joins two strings into a new one |
| `ft_strtrim` | Trims a set of characters from both ends |
| `ft_split` | Splits a string into an array using a delimiter |
| `ft_itoa` | Converts an integer to a string |
| `ft_strmapi` | Builds a new string by applying a function to each character |
| `ft_striteri` | Applies a function to each character in place |
| `ft_putchar_fd` | Writes a character to a file descriptor |
| `ft_putstr_fd` | Writes a string to a file descriptor |
| `ft_putendl_fd` | Writes a string and a newline to a file descriptor |
| `ft_putnbr_fd` | Writes an integer to a file descriptor |

### Part 3: Linked List Functions

```c
typedef struct s_list
{
	void			*content;
	struct s_list	*next;
}	t_list;
```

| Function | Description |
| :--- | :--- |
| `ft_lstnew` | Creates a new node |
| `ft_lstadd_front` | Adds a node at the beginning |
| `ft_lstsize` | Counts the nodes |
| `ft_lstlast` | Returns the last node |
| `ft_lstadd_back` | Adds a node at the end |
| `ft_lstdelone` | Frees one node using a custom deleter |
| `ft_lstclear` | Frees a node and all its successors |
| `ft_lstiter` | Applies a function to each node's content |
| `ft_lstmap` | Creates a new list by applying a function to each node |

---

## 🛠 Technical Choices

| Function | Decision |
| :--- | :--- |
| `ft_strlcat` | Measures `dst` with a loop bounded by `size` instead of `ft_strlen`, so it does not read past the buffer when `dst` has no null terminator within `size`. |
| `ft_atoi` | Accumulates digits in a `long` and applies the sign before converting to `int`, so parsing `INT_MIN` does not overflow. |
| `ft_strnstr` | Checks the `len` bound before reading a byte, so it works on buffers without a null terminator. |
| `ft_itoa`, `ft_putnbr_fd` | Work on a `long`, so `INT_MIN` needs no special case. |
| `ft_calloc` | Checks `size > (size_t)-1 / nmemb` before multiplying, preventing an undersized allocation. Zero-size requests are passed to `malloc`, as the subject requires a unique freeable pointer. |
| `ft_strrchr` | Uses a signed index so the reverse loop can stop at `-1`. |
| `ft_split` | Allocates the pointer array with `ft_calloc` and frees every earlier word if an allocation fails. |

Files that use no symbol from `libft.h` (`ft_isalpha`, `ft_isascii`, `ft_isdigit`, `ft_isprint`, `ft_tolower`, `ft_toupper`) do not include it, following the Norm rule that unused header inclusions are forbidden.

---

## 📚 Resources

### References

- *The C Programming Language* (2nd Edition), Brian W. Kernighan and Dennis M. Ritchie
- GNU C Library Manual and BSD manual pages (`man 3 strlen`, `man 3 memcpy`, `man 3 strlcat`, etc.)
- OpenBSD source of `strlcpy` / `strlcat`, for the return-value contract
- 42 Libft subject (version 19.3)
- The 42 Norm (version 4)

### AI Usage Description

All 43 functions in this library were designed and written by me. AI was used afterwards, in the following scopes only:

- **Code review of `ft_strlcat`:** A review session showed that measuring `dst` with `ft_strlen` ignores the `size` bound and reads past the buffer when `dst` holds no null terminator within `size`. I replaced the measurement with a bounded loop.
- **Code review of `ft_atoi`:** A sanitizer run pointed out that an `int` accumulator overflows while parsing `"-2147483648"`, even though that value is a valid `int`. I changed the accumulator to `long`.
- **Test harnesses (not submitted):** Differential test programs that compare each function against the system `libc` / `libbsd` under AddressSanitizer and UndefinedBehaviorSanitizer. These live outside the repository and are not part of the deliverable.
- **Discussion of the Norm:** Clarifying the "unused header inclusions are forbidden" rule and the preprocessor indentation rule, which led to the include removals listed under Technical Choices.
- **README structure:** Organising this document.

AI was not used to generate the implementation of any function in this library.

---

## 🔄 Post-submission Updates

The AI usage description above covers the project as submitted. Later, AI reviewed the repository and made small fixes to `ft_atoi`, `ft_strnstr`, `ft_lstsize`, `ft_memcmp`, `ft_striteri` and `ft_lstclear`, and redesigned this README.
