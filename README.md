# SLP Interpreter

## Overview
An interpreter for a simple programming language (SLP) that takes an abstract syntax tree as input and executes it. No parsing needed — the AST is constructed directly in code.

## Language Features
- **Statements:** compound (`s1; s2`), assignment (`a := expr`), print (`print(...)`)
- **Expressions:** variables, integer literals, arithmetic (`+`, `-`, `*`, `/`), sequence expressions (`stm, expr`)

## File Structure
```
.
├── slp.h       # Class definitions for AST nodes and SymbolTable
├── slp.cpp     # Interpreter implementation (submitted file)
├── prog.h      # Four test programs as pre-built ASTs
└── main.cpp    # Driver that runs all four test programs
```

## How to Run
```bash
g++ -o slp main.cpp slp.cpp && ./slp
```

## Expected Output
```
Program prog1 produce the following output:
8 7
80

Program prog2 produce the following output:
7 14 8
8

Program prog3 produce the following output:
3
6 9 6

Program prog4 produce the following output:
6 54
```

## Implementation Notes
- The symbol table is an `unordered_map<string, int>` that stores variables and their current values
- `EseqExp` executes a statement for its side effects (e.g. mid-expression assignments), then returns the value of the expression
- `PairExpList` prints a space after each value; `LastExpList` prints the final value with no trailing space
- `PrintStm` is the only place a newline is written, keeping each `print(...)` call on its own line
