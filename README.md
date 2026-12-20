# Maratona

Competitive programming: solutions, training and my algorithm notebook.

## Layout

| Folder | What goes there |
|---|---|
| `tools/` | Scripts: create, build and test solutions; the C++ template |
| `notebook/` | Algorithm library to print for contests (see [notebook/README.md](notebook/README.md)) |
| `contests/` | One folder per contest: `contests/<judge-or-event>/<edition>/` |
| `training/` | Topic practice: USACO Guide (`training/usaco/`), CSES, segment trees, ... |
| `scratch/` | Unsorted experiments: review and move or delete |

Folders are kebab-case (`round-1096-div3`, `brasil-2026`, `2026-prelims`); files use snake_case (`coin_combinations_ii.cpp`, `xor_properties.txt`).

Solutions are usually `a.cpp`, `b.cpp`, ... inside the contest folder. A problem worth reviewing later gets its own folder:

```
contests/bapc/2026-prelims/i-irritating-interruption/
├── README.md      statement, solution idea, mistakes, what to clean
├── solution.cpp   what I submitted
├── clean.cpp      the same idea, rewritten cleanly
└── samples/       1.in, 1.ans, ...
```

The folder sits where the single file would have been (`i.cpp` → `i-irritating-interruption/`), and the other problems of that contest or module stay as plain files next to it.

### USACO Guide

Path: `training/usaco/<division>/<module>/`, where `<module>` is the last part of the module's URL:

```
https://usaco.guide/bronze/intro-complete  →  training/usaco/bronze/intro-complete/
```

A problem goes in the module where the guide lists it, even when it comes from another judge (CSES, Codeforces, ...) or another division (Load Balancing Silver is listed in Bronze › Intro to Complete Search). If the Bronze and Silver versions of a problem are in the same module, keep one solution, since the Silver one also solves Bronze. Problems the guide doesn't list go in the topic folders of `training/`.

If the guide lists the same problem in more than one module, put a copy of the solution in each of those modules (Three Logos is in both `bronze/casework/` and `bronze/complete-rec/`), so it can be found from any of them. The copies don't update each other: after changing one, copy it over the others.

The folder name is copied from the URL as-is, even when it breaks the kebab-case rule (`https://usaco.guide/gold/PURS` → `training/usaco/gold/PURS/`). The divisions are `bronze`, `silver`, `gold` and `plat`.

### Testing

`test.sh` feeds the input through stdin, so a USACO solution that calls `file("name")` reads `name.in` instead and can't be checked this way. Keep the `file(...)` line commented while testing and uncomment it to submit.

## Tools

Add the tools to your `PATH` once (in `~/.bashrc`):

```bash
export PATH="$HOME/maratona/tools:$HOME/maratona/tools/math:$PATH"
```

| Command | What it does |
|---|---|
| `new.sh a b c` | Creates `a.cpp b.cpp c.cpp` from `tools/template.cpp` (never overwrites) |
| `build.sh a.cpp` | Compiles to `a.out` with sanitizers and warnings (skips if up to date) |
| `test.sh a.cpp` | Builds, then runs on `a*.in` and `samples/*.in`; compares with `.ans` files when present |
| `python tools/cf.py <url> <contest-folder>` | Creates a documented problem folder from a Codeforces problem page (needs `pip install requests beautifulsoup4`) |
| `gcd.sh`, `lcm.sh`, `factor.sh`, `divisors.sh` | Quick number-theory answers (`gcd.sh 12 18`) |

`tools/linux_commands.txt` has notes on `diff`, `time`, `uniq` and friends.

Compiled files (`*.out`, `*.exe`, and extensionless binaries inside solution folders) are ignored by git.
