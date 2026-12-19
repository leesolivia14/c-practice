# C Practice Roadmap

A set of small projects to rebuild systems-programming skills in C. Write every solution by hand, compile with the sanitizer, and use AI only to review and explain.

Standard compile command:

```
gcc -Wall -Wextra -g -fsanitize=address,undefined file.c -o file
```

Check items off as you finish them and commit each project in its own folder.

## Warm-ups (done)

- [x] Hello world
- [x] Count to 10
- [x] Command-line args (`argc`, `argv`)
- [x] Read a line with `fgets`
- [x] Reverse a string in place (index version)
- [x] `malloc` an array of ints

## Phase 1: Data structures

- [x] Linked list (`push_front`, `print_list`, `list_length`, `free_list`)
- [ ] Hash table with chaining (`set`, `get`, `delete`, `free`)
- [ ] Reverse a string, pointer version (`left` and `right` pointers)
- [ ] Dynamic array (`data`, `length`, `capacity`, grown with `realloc`)
- [ ] Stack and queue
  - [ ] Balanced-brackets checker using the stack
  - [ ] Simple calculator using the stack
- [ ] Binary search tree (insert, find, in-order print, free)

## Phase 2: Files and strings

- [ ] `wc` clone (lines, words, bytes from a file or stdin)
- [ ] `grep` clone (substring match, then `-n` and `-i`)
- [ ] Word-frequency counter using the hash table

## Phase 3: Memory

- [ ] Arena allocator
- [ ] Own `malloc`/`free` with a free list (splitting and coalescing)

## Phase 4: Processes

- [ ] `fork` and `wait` drills
- [ ] `exec` a command from a child process
- [ ] Tiny shell
  - [ ] Read, parse, and run a command
  - [ ] Built-in `cd` and `exit`
  - [ ] Pipes (`|`)
  - [ ] Redirects (`>` and `<`)

## Phase 5: Concurrency

- [ ] Race condition demo: two threads incrementing a shared counter, then fix with a mutex
- [ ] Producer-consumer with a ring buffer (mutex and condition variables)
- [ ] Dining philosophers (deadlock on purpose, then fix it)
- [ ] Semaphores (build one from a mutex and condition variable, or use `sem_t` for a bounded buffer)
- [ ] Thread pool with a work queue and clean shutdown

## Phase 6: Networking and observability

- [ ] TCP echo server
- [ ] Multi-client server (`poll` or threads)
- [ ] StatsD-style UDP server (aggregate counters in the hash table, print totals every 10 seconds)
- [ ] Key-value store over TCP with a text protocol (`SET` / `GET`)

## Resources

- *Operating Systems: Three Easy Pieces* (OSTEP), free online, with homework projects
- Beej's Guide to C and Beej's Guide to Network Programming, free online
- cppreference.com (use the `/w/c/` pages) for language and standard library reference
- `man 3 <function>` for library function details

## Habits

- Compile with `-Wall -Wextra -g -fsanitize=address,undefined`
- Read compiler warnings and fix them, don't ignore them
- Use `gdb` or the sanitizer report before asking for help
- Trace bugs on paper first
- Write a few tests per project
- Commit after each project with a short message
- Keep a README in each folder with the idea, how to build, and notes to self

## Notes

- Concurrency (Phase 5) is the part I enjoy most. The earlier phases help but are not strictly required, so it is fine to jump ahead after the hash table and circle back.