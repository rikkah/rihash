# rihash

A small, single-header hash table library in C. It stores `int`, `long`, `float`, `double`, or `char *` values under string keys, with an API that avoids macros at the call site.

## Status

This is a learning project, not a battle-tested production library. The core operations (insert, get, delete, resize) are tested, but the API and value-ownership rules are still simple. Read the limitations before using it.

## Features

- Single header: `#define HASH_TABLE_IMPLEMENTATION` in one `.c` file.
- String keys, with `int` / `long` / `float` / `double` / `char *` values.
- `_Generic` dispatch: `hash_table_insert("score", 100, &table)` picks the right function.
- Open addressing with linear probing and tombstones.
- No external dependencies beyond the C standard library.

## Requirements

- C11 or later (`_Generic` is required).
- No threading support. Do not share a table between threads without external locking.

## Usage

In exactly one `.c` file:

```c
#define HASH_TABLE_IMPLEMENTATION
#include "rihash.h"
```

In other files, just include the header:

```c
#include "rihash.h"
```

Example:

```c
#include <stdio.h>
#define HASH_TABLE_IMPLEMENTATION
#include "rihash.h"

int main(void) {
    hash_table table;
    if (hash_table_init(&table) != 0) {
        return 1;
    }

    hash_table_insert("score", 100, &table);

    int *score = hash_table_get_int("score", &table);
    if (score) {
        printf("%d\n", *score);
    }

    hash_table_delete("score", &table);
    hash_table_free(&table);
    return 0;
}
```

## API overview

| Function | Purpose |
|---|---|
| `hash_table_init` | Initialize an empty table. |
| `hash_table_insert_*` | Insert or overwrite a value. |
| `hash_table_get_*` | Return a pointer to the stored value, or `NULL`. |
| `hash_table_contain` | Check whether a key exists. |
| `hash_table_delete` | Remove a key. |
| `hash_table_free` | Release all memory owned by the table. |
| `hash_table_size` | Number of stored keys. |

`hash_table_insert` is a `_Generic` macro that dispatches to the matching `hash_table_insert_*` function.

## Limitations

- **No type tags.** The table does not remember whether a key holds an `int` or a `double`. Re-inserting the same key with a different type is not supported; calling the wrong getter is undefined behavior.
- **String values are not copied.** `hash_table_insert_string` stores the pointer you pass in. The string must outlive the table entry.
- **String literals and `const char *` are not handled by the `_Generic` macro.** Use a `char *` variable, or call `hash_table_insert_string` directly.
- **Not thread-safe.**
- **Keys are copied**, but there is no custom allocator or key-comparison hook.

## Building and testing

Compile with warnings enabled:

```sh
cc -std=c11 -Wall -Wextra -Wpedantic -fsanitize=address,undefined example.c
```

If you add tests, run them under AddressSanitizer and UndefinedBehaviorSanitizer before trusting the table with new code paths.

## License

MIT. See `LICENSE`.
