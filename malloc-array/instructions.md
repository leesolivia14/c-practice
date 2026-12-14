# malloc an Array of Ints

Goal: get comfortable asking for memory at runtime with `malloc`, using it like a normal array, and giving it back with `free`.

## The idea

So far your memory has been fixed-size arrays like `char line[100]`, which the compiler sets up for you. With `malloc` you ask for memory at runtime, and you are responsible for giving it back.

## The pieces

- `#include <stdlib.h>` for `malloc` and `free`.
- `int *arr = malloc(10 * sizeof(int));` asks for room for 10 ints. `sizeof(int)` is the size of one (usually 4 bytes), so you never hardcode it.
- `malloc` returns `NULL` if it fails, so check for that before using the memory.
- Once you have the pointer, `arr[i]` works exactly like it does on a normal array.
- `free(arr);` hands the memory back when you are done.

## Your task

1. Make this folder: `c-practice/malloc-array/` with a file called `malloc_array.c`.
2. Allocate space for 10 ints and check for `NULL`.
3. Fill it with a loop (for example, `arr[i] = i * i`).
4. Print every element.
5. `free` it, then return 0.
6. Compile with the sanitizer and run:

```
gcc -Wall -Wextra -g -fsanitize=address,undefined malloc_array.c -o malloc_array
./malloc_array
```

## Expected output

With `arr[i] = i * i`:

```
0 1 4 9 16 25 36 49 64 81
```

## Experiments

Do these one at a time, and restore the code after each.

- **Forget the `free`.** Comment it out and rerun. AddressSanitizer reports a memory leak and shows where the allocation happened.
- **Write past the end.** Try `arr[10] = 42;` (valid indexes are 0 to 9). The sanitizer catches it and prints a detailed report.
- **Use after free.** Add `printf("%d\n", arr[0]);` *after* `free(arr)`. The sanitizer catches this too.

Reading these reports is a skill on its own. Take a minute with each one and find the line number of your code in the stack trace.

## Think about

`sizeof(arr)` on a `malloc`'d pointer gives the size of the pointer (8 bytes on a 64-bit Mac), not the size of the array. Print it and compare it to `sizeof` on a regular `int nums[10]`. Why do they differ?

## Stretch goals

- Take the array size from `argv[1]` (convert it with `atoi` or `strtol`) instead of hardcoding 10.
- Write a function `int *make_squares(size_t n)` that allocates, fills, and returns the array. Who is responsible for calling `free` then?
- Try `calloc(10, sizeof(int))` and compare it to `malloc`. What is different about the starting contents?

## Notes to self

- What did the sanitizer report for each experiment?
- Why does `sizeof` behave differently for a pointer and an array?

weird quirk about dynamic arrays is that i cant rly figure out the length of the array unless i specify it (like how did with size_t n)