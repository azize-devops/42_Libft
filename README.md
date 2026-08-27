*This project has been created as part of the 42 curriculum by azdursun.*

# Libft - Your Very First Own C Library

## Description
Libft is the first individual project in the 42 curriculum. The goal of this project is to create a custom C library (`libft.a`) comprising reimplementations of standard C library functions (`libc`), as well as additional utility functions for memory management, string manipulation, file descriptor output, and linked list data structure operations.

This library serves as a foundational toolkit that will be reused and expanded across future C programming assignments at 42.

---

## Instructions

### Compilation and Usage
The project includes a `Makefile` configured with `-Wall -Wextra -Werror` flags using `cc` and `ar`.

- **Compile the library:**
  ```bash
  make
  ```
- **Clean object files (`.o`):**
  ```bash
  make clean
  ```
- **Clean object files and library archive (`libft.a`):**
  ```bash
  make fclean
  ```
- **Recompile library from scratch:**
  ```bash
  make re
  ```

### Linking with a C project
To use `libft.a` in your own program:
```bash
cc -Wall -Wextra -Werror main.c -L. -lft -o my_program
```
Include `libft.h` in your source files:
```c
#include "libft.h"
```

---

## Detailed Description of the Library

### Part 1 - Libc Reimplementations
- **Character Checks & Conversion:**
  - `ft_isalpha`: Checks for an alphabetic character.
  - `ft_isdigit`: Checks for a digit (0 through 9).
  - `ft_isalnum`: Checks for an alphanumeric character.
  - `ft_isascii`: Checks whether character fits in ASCII table.
  - `ft_isprint`: Checks for any printable character.
  - `ft_toupper`: Converts character to uppercase.
  - `ft_tolower`: Converts character to lowercase.
- **String Operations:**
  - `ft_strlen`: Calculates the length of a string.
  - `ft_strchr`: Locates first occurrence of character in string.
  - `ft_strrchr`: Locates last occurrence of character in string.
  - `ft_strncmp`: Compares two strings up to `n` characters.
  - `ft_strlcpy`: Size-bounded string copy.
  - `ft_strlcat`: Size-bounded string concatenation.
  - `ft_strnstr`: Locates a substring in a string of limited length.
  - `ft_atoi`: Converts a string representation of an integer to `int`.
- **Memory Operations:**
  - `ft_memset`: Fills memory with a constant byte.
  - `ft_bzero`: Erases data in the memory by writing zeroes.
  - `ft_memcpy`: Copies memory area.
  - `ft_memmove`: Copies memory area safely handling overlapping regions.
  - `ft_memchr`: Scans memory for a character.
  - `ft_memcmp`: Compares memory areas.
  - `ft_calloc`: Allocates and zeroes out heap memory.
  - `ft_strdup`: Duplicates a string using dynamic allocation.

### Part 2 - Additional Functions
- `ft_substr`: Extracts a substring from a string.
- `ft_strjoin`: Concatenates two strings into a newly allocated string.
- `ft_strtrim`: Trims characters from the beginning and end of a string.
- `ft_split`: Splits a string into an array of strings using a delimiter.
- `ft_itoa`: Converts an integer into a string.
- `ft_strmapi`: Creates a new string by applying a function to each character with its index.
- `ft_striteri`: Applies a function to each character of a string in place.
- `ft_putchar_fd`: Outputs a character to a given file descriptor.
- `ft_putstr_fd`: Outputs a string to a given file descriptor.
- `ft_putendl_fd`: Outputs a string followed by a newline to a file descriptor.
- `ft_putnbr_fd`: Outputs an integer to a given file descriptor.

### Part 3 - Linked List Functions
Using the `t_list` structure:
```c
typedef struct s_list
{
	void			*content;
	struct s_list	*next;
}	t_list;
```
- `ft_lstnew`: Creates a new list node.
- `ft_lstadd_front`: Adds a node at the beginning of the list.
- `ft_lstsize`: Counts the number of nodes in a list.
- `ft_lstlast`: Returns the last node of the list.
- `ft_lstadd_back`: Adds a node at the end of the list.
- `ft_lstdelone`: Deletes and frees a single node using a custom deleter.
- `ft_lstclear`: Deletes and frees an entire list of nodes.
- `ft_lstiter`: Applies a function to the content of each node.
- `ft_lstmap`: Maps a function over a list to create a new list.

---

## Technical Choices

- **`ft_strlcat`** measures the current length of `dst` with a bounded loop (`while (dst_len < size && dst[dst_len])`) instead of `ft_strlen`. This mirrors the BSD implementation, which uses `strnlen(dst, size)`, and prevents reading past the buffer when `dst` contains no null terminator within `size`.
- **`ft_atoi`** accumulates digits in a `long` rather than an `int`. Parsing `"-2147483648"` builds the intermediate value `2147483648`, which does not fit in an `int`; a `long` accumulator keeps the operation defined even though `INT_MIN` is a perfectly valid input.
- **`ft_itoa` and `ft_putnbr_fd`** use a `long` for the same reason, so that `INT_MIN` needs no special-case branch.
- **`ft_calloc`** checks `size > (size_t)-1 / nmemb` before multiplying, so an integer overflow cannot produce an undersized allocation. Zero-size requests are passed through to `malloc` rather than returning `NULL`, as the subject requires a unique freeable pointer.
- **`ft_strrchr`** uses a signed `int` index so the reverse loop can terminate at `-1`; an unsigned counter would wrap and loop forever.
- **`ft_split`** allocates its pointer array with `ft_calloc`, so the array is already null-terminated and partial cleanup on allocation failure is safe.
- Files that use no symbol from `libft.h` (`ft_isalpha`, `ft_isascii`, `ft_isdigit`, `ft_isprint`, `ft_tolower`, `ft_toupper`) do not include it, following the Norm rule that unused header inclusions are forbidden.

---

## Resources

### References
- *The C Programming Language* (2nd Edition) - Brian W. Kernighan, Dennis M. Ritchie
- GNU C Library Manual & BSD Manual Pages (`man 3 strlen`, `man 3 memcpy`, `man 3 strlcat`, etc.)
- OpenBSD source of `strlcpy` / `strlcat`, for the exact return-value contract
- 42 School Libft Subject Documentation (Version 19.3)
- 42 Norm (Version 4)

### AI Usage Description

All 43 functions in this library were designed and written by me. AI was used afterwards, in the following scopes only:

- **Code review of `ft_strlcat`:** A review session showed that measuring `dst` with `ft_strlen` ignores the `size` bound and reads past the buffer when `dst` holds no null terminator within `size`. I replaced the measurement with a bounded loop.
- **Code review of `ft_atoi`:** A sanitizer run pointed out that an `int` accumulator overflows while parsing `"-2147483648"`, even though that value is a valid `int`. I changed the accumulator to `long`.
- **Test harnesses (not submitted):** Differential test programs that compare each function against the system `libc` / `libbsd` under AddressSanitizer and UndefinedBehaviorSanitizer. These live outside the repository and are not part of the deliverable.
- **Discussion of the Norm:** Clarifying the "unused header inclusions are forbidden" rule and the preprocessor indentation rule, which led to the include removals listed under Technical Choices.
- **README structure:** Organising this document.

AI was not used to generate the implementation of any function in this library.