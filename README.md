*This project has been created as part of the 42 curriculum by pauhenr2*

# Get_Next_Line

## Description

**get_next_line** is a project at 42 SP that challenges students to code a function that reads a line from a file descriptor (like a text file or standard input) and returns it, ending with a newline character (`\n`) if one is present. 

The core goal of this project is to learn how to read files efficiently in C, master dynamic memory allocation (handling `malloc` and `free` without leaks), and understand how **static variables** preserve data state between multiple function calls.

---

## Technical Approach & Algorithm Justification

To solve this problem efficiently under the constraints of a dynamic `BUFFER_SIZE`, the project was designed around a **buffered reader and leftovers manager** algorithm.

### The Algorithm Flow

The process of reading and returning a line is broken down into four distinct phases, each managed by specialized helper functions:

1. **Reading into a Temporary Buffer (`read_file_line`):** 
    We allocate a temporary buffer of size `BUFFER_SIZE + 1`. We read from the file descriptor in a loop, appending the new chunks to our accumulated static buffer (`buf`) using `unite_release_buffers`. The loop stops as soon as we find a newline character (`\n`) in our accumulator or when `read` returns `0` (End of File).

2. **Extracting the Line (`find_line`):**
    Once we have a chunk of data containing at least one newline (or we reached the end of the file), we locate the first `\n`. We allocate exactly enough memory for this single line (including the `\n` and a null-terminator) and copy it.

3. **Updating the Leftovers (`update_buf`):**
    After extracting the current line, any remaining characters in the accumulator that belong to the *next* lines must be preserved. `update_buf` shifts these leftovers to the beginning of a newly allocated string, frees the old accumulator, and returns the new leftovers string.

4. **Edge-Case & Memory Safety:**
    Memory allocation failures and End of File (EOF) states are strictly monitored. If a read operation fails or the end of the file is reached with an empty buffer, all dynamically allocated memory is immediately freed, and the static pointer is reset to `NULL` to prevent dangling pointers and *use-after-free* bugs.

### Why this Algorithm?

* **Memory Efficiency:** Instead of reading the entire file into memory (which could crash the program on massive files), we read it in controlled chunks of `BUFFER_SIZE`. 
* **Dynamic Sizing:** Using `ft_substr` and dynamic concatenation ensures we only allocate the precise amount of memory needed for the line currently being returned.
* **Support for Multiple File Descriptors (Bonus):** By transitioning the static variable `char *buf` into an array of pointers `char *buf[FD_MAX]`, the algorithm tracks the read offset and leftover buffers of up to 1024 unique files simultaneously without interference.

---

## Instructions

### Compilation

You can compile your code along with a `main.c` testing file. The `BUFFER_SIZE` macro must be defined at compilation time to specify how many bytes are read at once:

    # Compiling the mandatory part
    cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl

    # Compiling the bonus part (multiple file descriptors)
    cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus

### Execution Example

To test the function, write a simple `main.c` that opens a file and calls `get_next_line` in a loop:

    #include "get_next_line.h"
    #include <fcntl.h>
    #include <stdio.h>

    int main(void)
    {
        int     fd;
        char    *line;

        fd = open("test.txt", O_RDONLY);
        if (fd < 0)
            return (1);
        while ((line = get_next_line(fd)) != NULL)
        {
            printf("%s", line);
            free(line);
        }
        close(fd);
        return (0);
    }

---

## Resources

### Documentation & Reference Materials
- [Code(quoi) - File Descriptor](https://www.codequoi.com/en/handling-a-file-by-its-descriptor-in-c/#what-is-a-file-descriptor)
- [GeeksforGeeks - Input-output system calls](https://www.geeksforgeeks.org/c/input-output-system-calls-c-create-open-close-read-write/)
- [GeeksforGeeks - Static variables in C](https://www.geeksforgeeks.org/c/static-variables-in-c/)
- [Tutorialspoint - C storage classes](https://www.tutorialspoint.com/cprogramming/c_storage_classes.htm)

### Use of AI in this Project
During the development and refactoring of this project, an AI assistant (Gemini) was used as a virtual peer reviewer. AI assistance was restricted to the following tasks:

* **Code Review & Bug Hunting:** The AI analyzed the structure of `get_next_line` to identify a subtle memory bug where the static pointer became a *dangling pointer* (pointing to a freed address) at End-of-File (EOF) states.
* **Type-Safety & Compiler Compliance:** Assisted in resolving arithmetic pointer warnings on `void *` pointers inside the custom `ft_calloc` function to ensure strict compliance with `-Wall -Wextra -Werror` compiler flags.
* **Boundary Validation:** Audited the bonus implementation logic to catch an "off-by-one" boundary error in the file descriptor limit check (`fd >= FD_MAX` instead of `fd > FD_MAX`).
* **Algorithmic Explanation:** Assisted in articulating and structuring the technical explanation of the buffered reading algorithm for this documentation.
