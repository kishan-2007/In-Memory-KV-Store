# Persistent In-Memory Key-Value Store (C++)

A lightweight CLI key-value database written in C++20. All CRUD operations run in RAM over a dynamically resized heap array (`Entry*`), backed by synchronous tab-delimited persistence (`storage.txt`) so records survive restarts.

## Features
- **In-memory CRUD:** Insert, View, Update, Delete, and Display All (prints total entry count and allocated `Entry` array size in bytes/slots)
- **Manual dynamic resizing:** Doubles capacity (`2 -> 4 -> 8 -> 16...`) via `new[]`/`delete[]` and pointer-reference passing (`Entry*&`)
- **O(1) swap-delete:** Replaces a deleted entry with the last active element to avoid shifting array slots
- **Disk persistence:** Loads `storage.txt` once at startup and writes full snapshots synchronously on every mutation
- **Input validation:** Strips leading/trailing whitespace (`" \n\t"`), rejects empty keys/values, duplicate keys, and keys containing `\t`

## Time Complexity
| Operation | Core Array Step | Full CLI Call | Notes |
| :--- | :--- | :--- | :--- |
| Insert | O(1) amortized | O(n) | O(n) array copy on resize (`capacity * 2`); full call also runs duplicate check (`findKey`) and `saveToFile` |
| View / Lookup | O(n) | O(n) | Linear scan over active entries |
| Update | O(1) after lookup | O(n) | Linear scan + in-place overwrite + `saveToFile` |
| Delete | O(1) after lookup | O(n) | Swap with last active element (order not preserved) + `saveToFile` |
| Disk Save | O(n) | O(n) | Rewrites active entries to `storage.txt` (`ios::trunc`) |

*Note:* `Total heap used` in Display All reports `capacity * sizeof(Entry)` (48 bytes per slot on 64-bit Apple Clang `libc++`); it excludes allocator metadata and heap buffers allocated by `std::string` objects exceeding small-string optimization.

## Build & Run
```bash
clang++ -std=c++20 -Wall -Wextra -fsanitize=address -g main.cpp -o kvstore
./kvstore
```

## Memory Safety Verification (macOS, Apple Clang)
- **AddressSanitizer (`-fsanitize=address -Wall -Wextra`):** 0 compile warnings/errors and 0 runtime errors across capacity resizing (`2 -> 4`), in-place updates, swap-delete, and startup recovery from `storage.txt`.
- **Leak Check (`leaks -atExit` & `MallocScribble=1`):** `0 leaks for 0 total leaked bytes` across multi-stage resizing (`2 -> 4 -> 8 -> 16`), long strings (>30 chars, exceeding `libc++` SSO), deleting down to 0 with slot reuse, startup reload resizing, and invalid-input early exits.

## Current Limitations & Planned Improvements
- Tab-delimited serialization rejects `\t` in keys and does not escape newlines inside values.
- Full-file rewrites (`ios::trunc`) scale poorly as entry count grows; planned upgrade is an append-only log (AOF).
- `SIGINT` (`Ctrl+C`) terminates before `delete[] entries` runs, and EOF (`Ctrl+D`) requires checking `getline` return status to exit cleanly.
- Currently procedural inside `main()`; planned refactor wraps ownership in a `KVStore` class (RAII destructor) and replaces linear scanning with a hash table for O(1) average lookup.
