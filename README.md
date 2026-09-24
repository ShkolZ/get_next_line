_This project has been created as part of the 42 curriculum by vbertych_

## Description

This is a recreation of getline function from C. It supports reading from multiple file descriptors at the same time without losing progress.

## Instructions

To compile directly with some program you can use:

```
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 -c get_next_line.c get_next_line_utils.c (some main.c)
cc get_next_line.o get_next_line_utils.o main.o -o gnl;

```

you can also create a lib with ar

The bonus version (`get_next_line_bonus.c`, `get_next_line_utils_bonus.c`) is compiled the same way.

## Algorithm

Every file descriptor gets its own `t_file` stored in a static array `files[FD_MAX]`, indexed by the fd. A `t_file` keeps:

- `buffer` – the last `BUFFER_SIZE` bytes read from the fd
- `len` – how many bytes of the buffer are valid
- `pos` – how many of them were already given out

When `get_next_line` is called:

1. If there is nothing left in the buffer (`pos == len`), `read()` fills it again.
2. The buffer is scanned from `pos` for `'\n'`. Everything up to and including the newline (or the whole rest of the buffer if there is none) is copied into a growing `t_line` and `pos` is moved forward.
3. Steps 1–2 repeat until a newline is found or `read()` returns 0 (end of file).
4. The line is copied into an exactly sized, null-terminated string and returned.
5. On end of file with nothing read, or on a read/malloc error, the `t_file` of that fd is freed and `NULL` is returned.

Why this way:

- Leftover bytes after a newline stay in the buffer, so no data is lost between calls and there is no need to copy or join a "stash" string every time.
- Because the state is kept per fd, reading several files in turns does not mix their lines up.
- The line buffer doubles its capacity when it gets full, so long lines take a few reallocations instead of one per `read()` call, and the result does not depend much on `BUFFER_SIZE`.

## Resources

Google was used to find what static variable is;
Google was used to find what -D flag does;
AI was used for further explanation when needed and some debugging
