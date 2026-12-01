*This project has been created as part of the 42 curriculum by mde-alme*

# get_next_line

## Description

The goal of the **get_next_line** project is to write a function that returns one line from a file descriptor when it is called:
 
```
char *get_next_line(int fd);
```
 
Repeated calls to `get_next_line()` returns the text pointed to by `fd` line by line, until there is nothing left to read.
 
**Behavior**
 
- Returns a line once it is read, **including** the terminating `\n`, except when the end of file is reached and the file does not end with a `\n`.
- Returns `NULL` when there is nothing else to read or when an error occurs.
- The size of the read buffer is set at compile time through the `BUFFER_SIZE` macro (default: `5` in the header).

**Bonus part**
 
The bonus version extends the use of the `get_next_line()` function so it can handle several file descriptors at the same time: in the bonus implementation, it is possible to alternate calls between fd 3, 4, 5, and so on, without losing the reading state of each one or returning a line from the wrong descriptor.

## Instructions

### Compilation
 
The functions (get_next_line() and all helper functions) are meant to be compiled together with your own `source_file`. The `BUFFER_SIZE` value can be chosen at compile time with `-D`:
 
```
# Mandatory part
cc -Wall -Wextra -Werror -D BUFFER_SIZE=<n> get_next_line.c get_next_line_utils.c source_file.c -o program
 
# Bonus part
cc -Wall -Wextra -Werror -D BUFFER_SIZE=<n> get_next_line_bonus.c get_next_line_utils_bonus.c source_file.c -o program
```
 
If `-D BUFFER_SIZE` is not given, the default value defined in the header (`5`) is used.

### Usage example (`source_file` example)
 
```
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"
 
int	main(void)
{
	int		fd;
	char	*line;
 
	fd = open("file.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

## Algorithm 

### Overview
 
The algorithm relies on a **static variable (`stash`)** that keeps, between calls, the characters that were read from the file descriptor but not yet returned to the caller.
 
Each call to `get_next_line(fd)` does the following:
 
1. **Validate the input.** If `fd < 0` or `BUFFER_SIZE <= 0`, return `NULL`.
2. **Fill the stash** (`ft_read_to_stash`). Allocate a buffer of `BUFFER_SIZE + 1` bytes and loop with `read()` while the stash does not yet contain a `\n` and the end of file has not been reached. Each chunk read is null-terminated and appended to the stash (`ft_append_buf`, built on `ft_strjoin`).
3. **Check for nothing to return.** If the stash is `NULL` or empty (EOF with nothing left, or a read error), free it, reset it to `NULL` and return `NULL`.
4. **Extract the line.** Find the index of the first `\n` (`ft_find_newline`). If found, extract the line. If not found, extract the entire stash - the line is the whole remaining stash (last line of a file without a trailing newline). The line is extracted with `ft_substr`.
5. **Update the stash.** The rest of the stash, after the returned line, is copied into a new string (the new stash) with `ft_substr`, and the old stash is freed. It is kept for the next call.

### Bonus: multiple file descriptors
 
The bonus version replaces the single stash with a **static array of pointers, `static char *stash[1024]`**, indexed by file descriptor. Each descriptor owns its own stash, so the reading state of one fd is never mixed with another. The logic of each call is the same as in the mandatory part, but it operates on `stash[fd]`. The size of 1024 corresponds to a common limit on the number of open file descriptors per process.

### Approach
 
- **A static stash is needed** because `read()` returns fixed-size chunks that rarely line up with line boundaries. A single `read()` can contain several lines, or a line can span several `read()` calls. The characters that were consumed from the file but belong to a later line must be remembered between calls, and a static variable can accomplish that.
- **Splitting the work into small helpers** (`ft_find_newline`, `ft_append_buf`, `ft_read_to_stash`) keeps each function short and easy to follow, and makes the error handling clearer.
- **Memory safety.** Every allocation failure and every read error (`read` returning `-1`) is handled by freeing the buffer, the stash and any partial line, and returning `NULL`. This avoids leaks and leaves the static stash in a clean state for later calls.

## Resources
Resources for this project included:

- `man` pages

- https://www.geeksforgeeks.org/

- 42 get_next_line Subject

### AI Usage
AI was used for:

- System calls, file descriptors, dynamic memory allocation related concepts clarification

- Testing and validating developed functions (particularly against memory leaks)