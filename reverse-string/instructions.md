# Reverse a String in Place

Goal: get pointers clicking again by reversing a string without making a second array.

## The idea

"In place" means you modify the original array. Use two positions, one at the start and one at the end, swap the characters at those positions, then move them toward each other until they meet.

For `hello`:

```
h e l l o      swap index 0 and 4  ->  o e l l h
  e l l        swap index 1 and 3  ->  o l l e h
    l          index 2 meets itself, done
```

## What you'll need

- A function: `void reverse(char *s)`. It takes a pointer to the first character, which is how any C string gets passed around.
- `strlen(s)` (from `<string.h>`) to find the end. The last real character is at index `len - 1`, not `len`, because index `len` is the `'\0'`.
- A temporary variable for the swap (`char tmp`), since you can't swap two values without somewhere to hold one.
- A loop that stops when the two positions cross.

## Your task

1. Make this folder: `c-practice/reverse-string/` with a file called `reverse.c`.
2. Write `reverse(char *s)` as described above.
3. In `main`, declare `char word[] = "hello";`, call `reverse(word);`, and print the result.
4. Compile and run:

```
gcc -Wall -Wextra -g reverse.c -o reverse
./reverse
```

## Why `char word[] = "hello";` and not `char *word = "hello";`

The array version copies the text into memory you're allowed to modify. The pointer version points at a string literal, which usually lives in read-only memory, so trying to reverse it will crash with a segfault. Once the array version works, try the pointer version on purpose so you know what that crash looks like.

## Test cases

| Input   | Expected output |
|---------|-----------------|
| `hello` | `olleh`         |
| `abcd`  | `dcba`          |
| `a`     | `a`             |
| `""`    | `""` (and no crash) |

The empty string is the sneaky one. Think about what `len - 1` does when `len` is 0, and remember that `size_t` is unsigned (it can't go below zero). If your program misbehaves there, that's the unsigned gotcha showing up for real.

## Stretch goals

- Compile with `-fsanitize=address,undefined` and rerun all the test cases.
- Make `main` take the string from `argv[1]` instead of hardcoding it.
- Reverse a string you read in with `fgets` (remember to strip the newline first).

## Notes to self

- What did I get wrong the first time?
- What does `s[i]` mean in terms of pointers?