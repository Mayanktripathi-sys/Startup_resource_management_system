# Startup Resource Management System

A menu-driven console program in C that helps a startup track resources (laptops, software licences, office supplies), approve or reject allocation requests against stock and budget, and keep records between runs.

Individual Assignment (PBL) - C Programming (DCSE0151), NIET Greater Noida.
Author: Mayank Tripathi, Roll No. 0261CSDS329, B.Tech CSE (Data Science-B).
SDGs: SDG 8 (Decent Work and Economic Growth), SDG 9 (Industry, Innovation and Infrastructure).

## Features
- Validates every entry (negative quantity or cost is rejected)
- Approves a request only if stock and budget allow it
- Stock grows dynamically (`malloc`, `calloc`, `realloc`, `free`)
- Saves to a binary file `store.dat` and a text copy `store.txt`; logs every request in `requests.txt`
- Jumps directly to record n using `fseek()`

## Modules
| Module | Concepts used |
|---|---|
| 1 | Algorithm, flowchart, data types, `scanf`/`printf` |
| 2 | Operators, if-else, switch, loops, arrays, strings |
| 3 | Functions, call by value / reference, static, recursion, pointers |
| 4 | Structures, nested structure, union, enum, typedef |
| 5 | Dynamic memory, text and binary file handling |

## Build and run
```
gcc -Wall -Wextra -o srms srms.c
./srms
```
Menu: 1 Add, 2 Allocate, 3 Display, 4 View record, 5 Save, 6 Exit (saves and exits).

## Sample tests
`tests/` has two sessions. Run 1 starts fresh; run 2 must be run after run 1 because it reloads the saved data.
```
./srms < tests/run1_input.txt
./srms < tests/run2_input.txt
```
Expected outputs are in `tests/run1_output.txt` and `tests/run2_output.txt`.

## Report
The final PBL report (with the GenAI declaration) is in `report/`.
