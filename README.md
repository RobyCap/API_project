# API Project

## Overview

This C program searches for a satisfying assignment of a propositional formula in conjunctive normal form (CNF). It uses a recursive DPLL-style search with unit propagation and a MOMs-inspired variable-selection heuristic.

If the input formula is satisfiable, the program prints `OK`. If it is not, the program removes the last clause from the in-memory formula and searches again. It repeats this process until the reduced formula is satisfiable.

The input file is never modified. Clause removal only affects the formula held in memory during the current run.

## Project background and authorship

This project was created for the *Algorithms and Data Structures* course (*Algoritmi e Principi dell'Informatica*) at Politecnico di Milano. It was originally developed for Linux and was made public after the course professor evaluated it.

The SAT-solving algorithm and its logic were designed and written by the author. AI assistance was used for README editing and mechanical code-maintenance tasks, such as bulk identifier renaming; it was not used to develop or write the solver logic.

The Linux version is in `linux/api_proj.c` and uses the POSIX `getline()` function. The root-level `api_proj.c` uses a local `portable_getline()` implementation instead.

The project was originally compiled on Linux using the Makefile in the `linux/` directory. The `linux/Makefile` contains compiler flags but does not define a build target.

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

To build the Linux version directly from the repository root:

```sh
gcc -Wall -Werror -std=gnu11 -O2 linux/api_proj.c -o linux/api_proj
./linux/api_proj < test/test1.txt
```

To compile the portable source from the repository root directly with GCC:

```sh
gcc -Wall -Werror -std=gnu11 api_proj.c -o api_proj
```

On Linux or macOS, pass a test file to standard input with shell redirection:

```sh
./api_proj < test/test1.txt
```

On Windows Command Prompt:

```bat
gcc -Wall -Werror -std=gnu11 api_proj.c -o api_proj.exe
api_proj.exe < test\test1.txt
```

In PowerShell, pipe the file contents to the program:

```powershell
gcc -Wall -Werror -std=gnu11 .\api_proj.c -o .\api_proj.exe
Get-Content -Raw .\test\test1.txt | .\api_proj.exe
```

The redirection or pipeline supplies the file as standard input; the program does not open or edit the test file itself.

## Output

- `OK` means the current formula is satisfiable.
- `KO` is printed once if the original input formula is unsatisfiable.
- After each failed search, `-1`, `-2`, and so on report the number of clauses removed so far.

For example, the `test/test1.txt` fixture produces:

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

The `test/` directory contains the sample inputs `test1.txt` through `test4.txt`, ordered by increasing complexity.

Suggestions for improving the code's readability or performance are always welcome.
