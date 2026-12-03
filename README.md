# API Project

## Overview

This C program searches for a satisfying assignment of a propositional formula in conjunctive normal form (CNF). It uses a recursive DPLL-style search with unit propagation and a MOMs-inspired variable-selection heuristic.

If the input formula is satisfiable, the program prints `OK`. If it is not, the program removes the last clause from the in-memory formula and searches again. It repeats this process until the reduced formula is satisfiable.

The input file is never modified. Clause removal only affects the formula held in memory during the current run.

## Input format

The program reads from standard input; it does not accept an input filename as a command-line argument.

1. The first line lists all variables used by the formula, separated by whitespace.
2. Each following line represents one clause. List its literals separated by whitespace.
3. Prefix a variable with `-` to make its literal negative. A literal without the prefix is positive.

For example:

```text
a b c
a -b
-c
```

This represents `(a OR NOT b) AND (NOT c)`. Declare every variable used in a clause on the first line. Variable names are case-sensitive and must not begin with `-`, which is reserved for negation. A blank clause line is ignored rather than interpreted as an empty clause.

Repeated copies of the same literal in a clause are discarded. A clause containing both a variable and its negation is treated as satisfied.

## Build and run

Compile from the repository root with GCC:

```sh
gcc -Wall -Werror -std=gnu11 api_proj.c -o api_proj
```

On Linux or macOS, pass a test file to standard input with shell redirection:

```sh
./api_proj < test2.txt
```

On Windows Command Prompt:

```bat
gcc -Wall -Werror -std=gnu11 api_proj.c -o api_proj.exe
api_proj.exe < test2.txt
```

In PowerShell, pipe the file contents to the program:

```powershell
gcc -Wall -Werror -std=gnu11 .\api_proj.c -o .\api_proj.exe
Get-Content -Raw .\test2.txt | .\api_proj.exe
```

The redirection or pipeline supplies the file as standard input; the program does not open or edit `test2.txt` itself.

## Output

- `OK` means the current formula is satisfiable.
- `KO` is printed once if the original input formula is unsatisfiable.
- After each failed search, `-1`, `-2`, and so on report the number of clauses removed so far.

For example, the current `test2.txt` fixture produces:

```text
KO
-1
-2
OK
```

Here the original formula is unsatisfiable; after removing two clauses from its end, the remaining formula is satisfiable. The program does not report a final `UNSAT` result for the original formula: it continues reducing the formula until it finds a satisfiable one.

## Implementation notes

- Variable names are mapped to integer IDs using a hash table.
- The formula is stored as a doubly linked list of clauses, with each clause holding its literals.
- The solver tracks literal occurrences to update clause state during assignments and rollback.
- The recursive search performs unit propagation, branches on selected variables, and backtracks when a conflict is found.
- If all clauses are removed, the resulting empty conjunction is treated as satisfiable.

The repository includes sample inputs such as `test2.txt`, `test10.txt`, `test13.txt`, `test14.txt`, and `testnuovo.txt`.
