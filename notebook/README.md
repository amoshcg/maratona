# Notebook

The algorithm library: the code to print and bring to contests.

## Format

Each algorithm is one `.cpp` file that documents itself with a header comment, so the printed code is also the documentation:

```cpp
/**
 * Name of the algorithm
 *
 * Use:   what problems it solves / how to recognize them
 * Note:  pitfalls, assumptions, variations
 * Time:  complexity
 * Seen:  problems in this repo where it was used
 */
```

Keep the code short and contest-ready: no I/O templates or `main` (or a tiny `main` only when it shows the usage).

## Contents

| Folder | Files |
|---|---|
| `graph/` | `kahn.cpp`, `dijkstra.cpp` |
| `strings/` | `hashing.cpp`, `manacher.cpp`, `split_sentence.cpp` |
| `math/` | `binary_exponentiation.cpp`, `matrix_exponentiation.cpp`, `factorization.cpp`, `mod_inverse_combinations.cpp`, `xor-properties.txt` |
| `geometry/` | `definitions.cpp` |
| `misc/` | `kadane.cpp`, `coordinate_compression.cpp` |
| | `pitfalls.txt`: common bugs (binary search bounds, lazy propagation, floating point) |

`kahn.cpp` already follows the format; the other files still need their header and some still have a `main` from when they were written.
