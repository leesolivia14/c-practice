# Hash Table (separate chaining)

Goal: build a hash table from scratch. It reuses everything from the linked list (structs, `malloc`, walking `next` pointers, `free`) and adds string handling and a hash function.

## The idea

A hash table maps keys to values (for example, `"apple"` to `3`). It is an array of **buckets**, and each bucket is a linked list of entries.

1. Run the key through a **hash function** to turn the string into a number.
2. Take that number modulo the number of buckets to pick a bucket.
3. Walk that bucket's list to find, insert, or delete the entry.

```
buckets[0] -> NULL
buckets[1] -> [apple|3] -> [grape|7] -> NULL
buckets[2] -> NULL
buckets[3] -> [pear|1] -> NULL
```

Two keys landing in the same bucket is called a **collision**. Chaining (a list per bucket) is how you handle it.

## The pieces

```c
struct Entry {
    char *key;             // heap copy of the key string
    int value;
    struct Entry *next;
};

struct Table {
    struct Entry **buckets;   // array of pointers to the first entry in each bucket
    size_t nbuckets;
};
```

A string hash function (djb2). Use `unsigned long` so the math wraps around safely:

```c
unsigned long hash(const char *s) {
    unsigned long h = 5381;
    int c;
    while ((c = (unsigned char)*s++) != 0) {
        h = h * 33 + c;
    }
    return h;
}
```

Pick the bucket with `hash(key) % table->nbuckets`.

## Functions to write

Write them in this order and test each before moving on:

1. `struct Table *table_create(size_t nbuckets)`
   Allocate the table, then allocate the buckets array with `calloc(nbuckets, sizeof(struct Entry *))` so every bucket starts as `NULL`.
2. `int table_set(struct Table *t, const char *key, int value)`
   If the key already exists, update its value. Otherwise, allocate a new entry, copy the key, and insert it at the front of the bucket's list. Return 0 on success and -1 if an allocation fails.
3. `int *table_get(const struct Table *t, const char *key)`
   Return a pointer to the value, or `NULL` if the key is not found.
4. `int table_delete(struct Table *t, const char *key)`
   Unlink and free the entry. Return 1 if something was deleted, 0 if not. Deleting the first entry in a bucket is a special case.
5. `void table_free(struct Table *t)`
   Free every entry (and its key), then the buckets array, then the table itself.

## Why copy the key

Store your own copy of the key (`malloc(strlen(key) + 1)` then `strcpy`, or `strdup`). If you only store the caller's pointer, the key can change or disappear later, and your table would point at garbage. This also means `table_free` has to free each key as well as each entry.

## Compile and run

```
gcc -Wall -Wextra -g -fsanitize=address,undefined hashtable.c -o hashtable
./hashtable
```

## Test cases

| Operation | Expected |
|-----------|----------|
| `get` on an empty table | `NULL` |
| `set("apple", 3)`, then `get("apple")` | 3 |
| `set("apple", 5)` again, then `get("apple")` | 5 (updated, not duplicated) |
| `get("missing")` | `NULL` |
| `delete("apple")`, then `get("apple")` | `NULL` |
| `delete("missing")` | returns 0, no crash |
| Delete the first, middle, and last entry of a bucket | list stays intact |
| `table_free` | sanitizer reports no leaks |

To force collisions on purpose, create a table with 1 or 2 buckets so every key shares a list. Then all your insert, find, and delete paths get exercised.

## Experiments

- **Skip `table_free`.** The sanitizer reports a leak for every entry, key, and the buckets array.
- **Forget to free the keys** but free everything else. Which allocations does the report blame?
- **Use `malloc` instead of `calloc`** for the buckets array. Do your bucket pointers start as `NULL`? What happens on the first `get`?
- **Print the bucket index** for a handful of keys with 16 buckets. How evenly do they spread?

## Stretch goals

- Print the whole table (bucket number and the chain in each bucket), which helps a lot when debugging.
- Track the number of entries, and **resize** (double `nbuckets` and re-insert every entry) when the load factor (entries / buckets) goes above about 0.75. Remember that old bucket indexes are no longer valid after a resize.
- Make the value generic with `void *` and see what that does to ownership and freeing.
- Build a word-frequency counter: read words from a file and count them with your table.

## Notes to self

- Why is `hash % nbuckets` needed, instead of using the hash directly?
- Why does the key have to be copied?
- What is the special case when deleting the first entry in a bucket?