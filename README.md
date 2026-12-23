# get_next_line

![42](https://img.shields.io/badge/42-Urduliz-000000)
![C](https://img.shields.io/badge/C-99-A8B9CC)

A function that returns **one line at a time** from a file descriptor — a file,
standard input or a pipe — no matter how long the lines are.

```c
char *get_next_line(int fd);
```

## How it works

- The file is read in chunks of `BUFFER_SIZE` bytes with `read()`.
- A **static variable** keeps whatever was read after the last `\n`, so the next
  call continues exactly where the previous one stopped.
- Each call returns a newly allocated line (including its `\n`), or `NULL` at the
  end of the file or on error. The caller frees it.

Tested with `BUFFER_SIZE` = 1, 42 and 10000, and with no memory leaks under Valgrind.

## Usage

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int main(void)
{
    int   fd = open("file.txt", O_RDONLY);
    char *line;

    while ((line = get_next_line(fd)))
    {
        printf("%s", line);
        free(line);
    }
}
```

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c
```

Written following the 42 Norm.
