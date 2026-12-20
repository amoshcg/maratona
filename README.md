# Maratona

Competitive programming: solutions, training and my algorithm notebook.

## Layout

| Folder | What goes there |
|---|---|
| `notebook/` | Algorithm library to print for contests (see [notebook/README.md](notebook/README.md)) |
| `contests/` | One folder per contest: `contests/<judge-or-event>/<edition>/` |
| `usaco/` | USACO Guide problems, by division and module (see below) |
| `cses/` | CSES Problem Set |
| `training/` | Topic practice: segment trees, DP, ... |

Every problem has topic tags in its header (`Tags:`) and is listed by tag in [PROBLEMS.md](PROBLEMS.md). Problems still to solve are listed in [UPSOLVE.md](UPSOLVE.md), each with an ID and tags; [CLAUDE.md](CLAUDE.md) describes how Claude pulls one for practice.

Folders are kebab-case (`round-1096-div3`, `brasil-2026`, `2026-prelims`); files use snake_case (`coin_combinations_ii.cpp`, `xor_properties.txt`).

Contest solutions are `a.cpp`, `b.cpp`, ... inside the contest folder; elsewhere the file is named after the problem. Each solution is a single file: a header comment documenting the problem (in Portuguese), then the solution written to be read.

```cpp
/*
 * <Problem name> — <contest or source>
 * <link to the statement>
 * Tags: dp, knapsack
 *
 * Problema: what is asked, in a few lines.
 *
 * Ideia: the key observations and the algorithm.
 *
 * Complexidade: O(...)
 *
 * Erros: what went wrong on the way (optional).
 */
#include <bits/stdc++.h>
...
```

The code is the solution that passed, cleaned up: no debug helpers or unused macros, clear names, short comments where a step isn't obvious. USACO solutions keep the `freopen` line commented so the file can be tested through stdin; uncomment it to submit.

### USACO Guide

Path: `usaco/<division>/<module>/`, where `<module>` is the last part of the module's URL:

```
https://usaco.guide/bronze/intro-complete  →  usaco/bronze/intro-complete/
```

The folder name is copied from the URL as-is, even outside kebab-case (`https://usaco.guide/gold/PURS` → `usaco/gold/PURS/`). The divisions are `bronze`, `silver`, `gold` and `plat`.

Each problem has **one** solution file, in the module where the guide lists it, even if it comes from another judge or division (Load Balancing Silver is listed in Bronze › Intro to Complete Search). Bronze and Silver versions in the same module share one file, since the Silver solution also solves Bronze. Every other place the problem belongs, another module that lists it, `cses/` or a topic folder of `training/`, gets a relative symbolic link to that file:

```bash
ln -sr usaco/gold/PURS/salary_queries.cpp training/segment-tree/salary_queries.cpp
```

Problems the guide doesn't list live only in `cses/` or the topic folders. On GitHub a link opens as the path it points to; on Windows, clone with `git clone -c core.symlinks=true` (needs Developer Mode).

## Tools

The scripts to create, build and test solutions (`new.sh`, `build.sh`, `test.sh`) and the C++ template live in [maratona-tools](https://github.com/amoshcg/maratona-tools).

Compiled files (`*.out`, `*.exe`, and extensionless binaries inside solution folders) are ignored by git.
