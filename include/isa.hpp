#pragma once

#include <string>
#include <vector>

enum class Opcode {
    LOAD,   // LOAD reg, imm
    STORE,  // STORE reg, addr
    ADD,    // ADD reg1, reg2  (reg1 = reg1 + reg2)
    SUB,    // SUB reg1, reg2  (reg1 = reg1 - reg2)
    JMP,    // JMP label
    JMPZ,   // JMPZ reg, label (jump to label if reg == 0)
    HALT    // HALT
};

struct Instruction {
    Opcode opcode;
    int reg1 = -1;
    int reg2 = -1;
    int immediate = 0;
    std::string labelDef = ""; // Label defined at this instruction
    std::string label = "";    // Target label for jumps (unresolved)
    int jumpAddress = -1;      // Resolved absolute address for jumps
};
