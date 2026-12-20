# Instructions for Claude

This repository is for studying and documenting competitive programming problems. Talk to the owner in Portuguese. The repo layout and the solution file format are in [README.md](README.md).

## Tags and pulling by category

Every solution file has a `Tags:` line right after the link, with topics from the vocabulary already used in [PROBLEMS.md](PROBLEMS.md) (dp, greedy, segment-tree, graphs, ...). Create a new tag only if none fits.

- When adding or solving any problem, give it tags and add/update its row in `PROBLEMS.md` (the "By tag" list and the "All problems" table).
- When the owner asks for a problem by category, not necessarily unsolved ("puxa uma de segment tree", "quero revisar dp"), use `PROBLEMS.md`: unsolved ones are for solving (follow the upsolving rules below); solved ones are for review, so show the file (statement, idea and code) when asked.

## Upsolving

[UPSOLVE.md](UPSOLVE.md) lists every problem the owner still has to solve, each with an ID (`U01`, `U02`, ...), a link, the file (if one exists), topic tags and a status. Files of unsolved problems carry the same ID in the header: `Status: NÃO RESOLVIDO [Uxx]`.

### "Pull a problem" (puxar uma questão)

When the owner asks for an unsolved problem ("puxa uma questão", "puxa a U07", "puxa uma de dp", "uma do USACO"):

1. Read `UPSOLVE.md` and pick a row with status `pendente` that matches the request (ID, tag, source). With no filter, pick the lowest ID.
2. Show the ID, the problem name, the link and the file. If the file exists, show its header (statement summary). If the header says there was an earlier attempt, mention that it is in the git history.
3. **Do not give the solution or the idea.** The owner wants to solve it alone. Give hints only when asked, one at a time, from the smallest nudge to the more revealing ones.
4. If the problem has no file yet (rows with `—`), create it in the right folder (README rules; Codeforces gyms without a known event go to `contests/codeforces-gym/<gym id>/<letter>.cpp`) as a stub with the header and `Status: NÃO RESOLVIDO [Uxx]`, and put the path in `UPSOLVE.md`.

### When the owner solves it

1. Put the accepted solution in the file, following the README format: header with link, `Tags`, `Problema`, `Ideia`, `Complexidade`, and `Erros` if something went wrong on the way. Keep the owner's code and names, only cleaned up. Remove the `Status` line.
2. Change the row in `UPSOLVE.md` to `resolvido`, and its status in `PROBLEMS.md` too. Keep the row, so the history of what was upsolved stays visible.
3. Commit with a message like `upsolve U07: <problem name>` and push to the branch the owner is using.

### When a new problem is left unsolved

Add a row to the end of `UPSOLVE.md` with the next free ID, create the stub file as above and add it to `PROBLEMS.md`. Fill the tags when the topic is known; use `?` otherwise.

### Do not

- Never fix an unsolved problem on your own, even if you see the bug: mark it as unsolved and let the owner fix it.
- Never renumber IDs: an ID always points to the same problem.
