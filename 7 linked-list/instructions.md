# Singly Linked List

Goal: build a linked list from scratch, get comfortable with pointers to structs, and practice the `malloc`/`free` discipline on many small allocations. This is the bridge to the hash table.

## The idea

An array keeps its elements side by side in one block of memory. A linked list allocates each element separately and chains them together with pointers. Each node holds a value and the address of the next node, and the last node's `next` is `NULL`.

```
head -> [1 | •]-> [2 | •]-> [3 | NULL]
```

## The pieces

```c
struct Node {
    int value;
    struct Node *next;
};
```

The struct contains a pointer to its own type. That is what makes the chain possible.

Keep a pointer to the first node: `struct Node *head = NULL;` means "empty list".

Useful syntax: if `n` is a `struct Node *`, then `n->value` and `n->next` access its fields (shorthand for `(*n).value`).

## Your task

1. Make this folder: `c-practice/linked-list/` with a file called `list.c`.
2. Write these functions in order, and test each one before moving on:
   1. `struct Node *push_front(struct Node *head, int value)`
      `malloc` a new node, set its value, point its `next` at the old head, and return the new node as the new head. Check for `NULL` from `malloc`.
   2. `void print_list(const struct Node *head)`
      Walk with a pointer until it is `NULL`, printing each value.
   3. `size_t list_length(const struct Node *head)`
      Count the nodes by walking the chain. (A pointer does not remember a length, so you find it by walking.)
   4. `void free_list(struct Node *head)`
      Free every node. See the trap below.
3. In `main`: push 1, 2, 3, print the list (you should see `3 2 1`, since you add at the front), print the length, then free the list.

## Compile and run

```
gcc -Wall -Wextra -g -fsanitize=address,undefined list.c -o list
./list
```

## The trap in `free_list`

If you `free(node)` and then read `node->next`, that is use-after-free. Save `next` into a temporary variable **before** you free the node.

## Expected output

```
3 2 1
length = 3
```

## Experiments

- **Skip `free_list`.** The sanitizer reports a leak for every node.
- **Read `node->next` after `free(node)`.** The sanitizer reports a heap-use-after-free and shows where it was freed.
- **Print an empty list** (`head = NULL`). Does your `print_list` and `list_length` handle it without crashing?

## Test cases

| Operation | Expected |
|-----------|----------|
| Empty list, `list_length` | `0` |
| Empty list, `print_list` | prints nothing, no crash |
| Push 1, 2, 3 then print | `3 2 1` |
| `free_list` on an empty list | no crash |

## Stretch goals

- `push_back`: add at the end. Think about what you have to walk through to find the end, and how a wrapper struct (`struct List { struct Node *head; size_t length; }`) would help.
- `reverse_list`: the same idea as reversing a string, but rewire the `next` pointers instead of swapping values.
- `remove_value`: delete the first node containing a given value. Removing the head is a special case.
- Change `free_list` and `push_front` to take a `struct Node **head` and see why that can be easier to use.

## Notes to self

- Where did the sanitizer catch me?
- Why must `next` be saved before `free`?
- What is the difference between `node.value` and `node->value`?