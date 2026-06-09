# Python 2.7 Assembler Project (C)

## Project Goal

This repository contains a C implementation of the early stages of a Python 2.7 assembler pipeline. The project reads Python assembly source files (`.pys`) and is intended to build a Python bytecode-related object (`.pyc` workflow target).

The coursework was split into four deliverables:

1. Deliverable 1: Regular-expression engine.
2. Deliverable 2: Lexical analysis (lexeme extraction).
3. Deliverable 3: Syntax analysis (parser and Python object scaffolding).
4. Deliverable 4: Bytecode generation and serialization (not completed in this version).

## Repository Structure

```text
.
|- .gitignore
|- README.md
|- Makefile
|- include/
|  |- pyas/      # Public headers
|  |- unitest/   # Unit test framework headers
|- src/          # Library implementation files
|- prog/         # Main programs
|- tests/        # Unit tests
|- test-data/    # Test fixtures and expected data
|- image/        # Non-code images (kept minimal for publication safety)
```

## Build and Run

Build all programs and tests:

```bash
make
```

Run lexer example:

```bash
./prog/lexer.exe test-data/lex/regexp_file.txt test-data/lex/source/totor_1.pys
```

Run parser entrypoint:

```bash
./prog/parser.exe test-data/lex/regexp_file.txt test-data/lex/source/totor_1.pys
```

Run all test executables:

```bash
make runtests
```

## Current Status

1. Regex engine and lexer are implemented and tested.
2. Parser support is partially implemented and under stabilization.
3. Python object serialization/bytecode generation is not complete in this repository version.

## Publication Safety

This public repository intentionally excludes school-specific artifacts when there is any doubt about redistribution rights.

Public by default:

1. Source code (`src`, `include`, `prog`).
2. Tests and fixtures required to validate code behavior.
3. Build files and this README.

Private by default:

1. Course/subject PDF documents.
2. Planning/management artifacts and related screenshots.
3. Any document that may contain institution-specific distribution restrictions.

## Notes

1. The parser was completed only to a practical level for coursework milestones.
2. The full bytecode pipeline (Deliverable 4) remains out of scope for this published version.