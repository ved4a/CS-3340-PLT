# Project Report: PLT Programming Assignment 4

## Overview
This workspace implements a Flex/Bison-based front end for a small Pascal-like language (.np files). The toolchain builds symbol tables, generates three-address intermediate quads, and emits skeletal x86-64 assembly. Core components:

- **Vedaa_Anand_PA4.y** – Bison grammar with semantic actions that create scopes, enforce type rules, and produce quads. It now tracks `DataType` through expressions, validates assignments, conditions, and calls, and populates parameter metadata.
- **Vedaa_Anand_PA4.l** – Flex lexer that tokenizes keywords, identifiers, numeric literals, and quoted strings while updating `yylineno`.
- **Vedaa_Anand_PA4_translator.c / .h** – Shared runtime responsible for symbol tables, quad storage, semantic diagnostics, string literal interning, and quad-to-assembly lowering. Enhancements include redeclaration checks, stack-frame bookkeeping, argument passing, and string-aware code emission.
- **Makefile** – Regenerates parser/lexer sources (`bison`, `flex`) and links the `compiler` executable.

## Build & Usage
```
make clean && make    # rebuilds the compiler
./compiler p1.np      # parses file, writes quads + assembly
```
Output files default to `Vedaa_Anand_PA4_quads.out` (symbol tables + quads) and `Vedaa_Anand_PA4_quads.asm` (x86-64 text + data sections).

## Semantic Checking Improvements
- Detects redeclarations within a scope and missing identifiers in expressions or assignments.
- Ensures integer-only arithmetic and relational operators, verifying operands share the same type.
- Validates `if`/`while` conditions, function parameter counts, and argument types.
- Tracks return types via an implicit `retVal` symbol and stops compilation if semantic errors were reported.

## Quad & Assembly Generation
- Maintains a resizable quad array with explicit relational metadata for conditional jumps.
- Emits `OP_PARAM` and `OP_CALL` quads for argument passing; assembly pushes arguments (right-to-left), calls the function, adjusts the stack, and stores return values according to type.
- Generates `.data` entries for globals and interned string literals, plus `.text` prologue/epilogue scaffolding for `main` and other functions.

## Testing Performed
- `make clean && make`
- `./compiler p1.np`
- `./compiler p2.np`
- `./compiler p5.np`

Each run produced the expected quad listing and assembly without crashes.

## Known Limitations & Next Steps
1. Bison still reports one reduce/reduce conflict; analyze with `bison -Wcounterexamples` to ensure no ambiguous parse remains.
2. Assembly backend does not yet cover I/O quads (`OP_READ`, `OP_PRINT`) or boolean short-circuiting; extend emitter helpers accordingly.
3. Introduce automated regression tests (e.g., shell script diffing outputs) to guard semantic and codegen changes.
