# nanoPascal (nP) Compiler

A complete compiler implementation for nanoPascal, a minimal Pascal-like programming language, built as part of a four-assignment compiler construction project.

## Overview

nanoPascal (nP) is a nano-sized language designed based on PASCAL, featuring a simplified syntax and semantics suitable for educational compiler implementation. This repository contains the complete compiler toolchain, from lexical analysis to x86 assembly code generation.

## Language Features

### Core Characteristics
- **Program Structure**: Programs begin with a name and execute a main code block between `BEGIN` and `END`, terminated with a dot (`.`)
- **Comments**: Single-line comments enclosed in curly braces `{ }`
- **Data Types**: 32-bit `INTEGER` and `STRING` types
- **Scoping**: Lexical scoping with program-level scope and function-level scopes (no block scope)
- **Declaration**: All variables must be declared before use

### Supported Operations
- **Arithmetic**: Addition (`+`), subtraction (`-`), multiplication (`*`), division (`/`) on INTEGER types
- **Relational**: `<`, `>`, `<=`, `>=`, `==`, `<>` (not equal)
- **Assignment**: Standard assignment operator (`:=`)

### Control Structures
- **Conditional**: `IF-THEN-ELSE` statements with Boolean conditions
- **Loops**: `WHILE-DO` loops with Boolean conditions
- **Compound Statements**: Multiple statements grouped within `BEGIN-END` blocks (nestable)

### I/O Functions
- `readln`: Read INTEGER values from input
- `write`: Print INTEGER variables/constants or STRING literals
- `writeln`: Print with newline

## Project Structure

This repository is organized into four major assignments, each building upon the previous:

### Assignment 1: Lexical Analyzer
- Implementation using **Flex**
- Tokenizes nP source code according to lexical grammar
- Identifies keywords, identifiers, literals, operators, and delimiters

### Assignment 2: Parser
- Implementation using **Bison**
- Constructs parse trees based on phrase structure grammar
- Performs syntax validation and reports errors

### Assignment 3: Machine-Independent Code Generator
- Syntax-directed translation using **Bison actions**
- Generates Three-Address Code (TAC) as intermediate representation
- Performs semantic analysis and type checking

### Assignment 4: Target Code Generator
- Simple code generation by table lookup
- Translates TAC to **x86 assembly language**
- Produces executable assembly code for x86 processors

## Example Program

```pascal
MyProgram
VAR
    x, y, result : INTEGER;
BEGIN
    { Read two numbers }
    readln(x);
    readln(y);
    
    { Calculate sum }
    result := x + y;
    
    { Print result }
    write('Sum is: ');
    writeln(result);
    
    { Conditional example }
    IF result > 10 THEN
        writeln('Result is greater than 10')
    ELSE
        writeln('Result is 10 or less');
END.
```

## Building and Running

### Prerequisites
- Flex (lexical analyzer generator)
- Bison (parser generator)
- GCC or compatible C compiler
- Make (build automation)

### Build Instructions
```bash
# Navigate to specific assignment directory
cd assignment-X

# Build the compiler
make

# Run the compiler on an nP source file
./compiler input.np
```

## Grammar Highlights

### Lexical Elements
- **Keywords**: `PROGRAM`, `VAR`, `INTEGER`, `STRING`, `BEGIN`, `END`, `IF`, `THEN`, `ELSE`, `WHILE`, `DO`, `readln`, `write`, `writeln`
- **Operators**: `:=`, `+`, `-`, `*`, `/`, `<`, `>`, `<=`, `>=`, `==`, `<>`
- **Delimiters**: `;`, `,`, `.`, `:`, `(`, `)`, `{`, `}`

### Syntax Rules
- Statements are semicolon-separated
- Variable declarations use `VAR` keyword with colon-separated type annotations
- Functions can be declared with local scopes
- Boolean expressions cannot be stored in variables (only used in control flow)

## Technical Details

### Intermediate Representation (TAC)
Three-Address Code format used:
- Simple, machine-independent instructions
- Maximum of three operands per instruction
- Facilitates optimization and code generation

### Target Architecture
- x86 assembly language subset
- Standard calling conventions
- Register allocation strategies

## Limitations

nanoPascal intentionally omits many features of full Pascal:
- No arrays or records
- No pointer types
- No user-defined types
- Limited function support
- No Boolean variable storage
- No FOR loops (only WHILE)

## Contributing

This is an educational project. Each assignment builds incrementally on compiler construction principles:
1. Lexical analysis and tokenization
2. Syntax analysis and parsing
3. Semantic analysis and intermediate code generation
4. Code generation and optimization

## Acknowledgments

This compiler project is based on standard compiler construction techniques and Pascal language design principles.