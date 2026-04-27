# Aether: Custom ISA Assembler & Runtime Linker
<p align="left">
  <img src="https://img.shields.io/badge/C%2B%2B17-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white" alt="C++" />
  <img src="https://img.shields.io/badge/Linux_Internals-FCC624?style=for-the-badge&logo=linux&logoColor=black" alt="Linux" />
  <img src="https://img.shields.io/badge/CMake-064F8C?style=for-the-badge&logo=cmake&logoColor=white" alt="CMake" />
</p>
Aether is a custom Ahead-of-Time (AOT) assembler and runtime execution engine built entirely in strict C++17 without any external dependencies.

## Architecture

Aether is composed of several core modules:

- **ISA (`include/isa.hpp`)**: Defines the custom Instruction Set Architecture and the intermediate `Instruction` representation.
- **Assembler (`include/assembler.hpp` & `src/assembler.cpp`)**: A Lexer and Parser frontend that tokenizes assembly string input and converts it into a sequence of `Instruction` objects.
- **Linker (`include/linker.hpp` & `src/linker.cpp`)**: A 2-pass linker. Pass 1 scans for jump labels (e.g., `LOOP:`) and builds a symbol table. Pass 2 resolves those labels into absolute instruction indices.
- **Virtual Machine (`include/vm.hpp` & `src/vm.cpp`)**: An execution engine with 8 virtual registers, 256 bytes of memory, a Program Counter (PC), and a fetch-decode-execute loop.

## Custom ISA

The following opcodes are supported:
- `LOAD reg, imm`: Load an immediate integer value into a register (R0-R7).
- `STORE reg, addr`: Store the lower 8 bits of a register into a specific memory address (0-255).
- `ADD reg1, reg2`: Add the value of `reg2` into `reg1`.
- `SUB reg1, reg2`: Subtract the value of `reg2` from `reg1`.
- `JMP label`: Unconditionally jump to a label.
- `JMPZ reg, label`: Jump to a label if the value in `reg` is 0.
- `HALT`: Stop execution.

## Building and Running

### Prerequisites
- CMake 3.14 or higher
- A C++17 compatible compiler

### Build Instructions

```sh
cmake -B build
cmake --build build
```

### Running

```sh
./build/Aether
```

This will assemble, link, and execute the sample countdown loop program in `src/main.cpp`.
