#include "../include/linker.hpp"
#include <unordered_map>
#include <stdexcept>

void Linker::link(std::vector<Instruction>& instructions) {
    std::unordered_map<std::string, int> symbolTable;

    for (int i = 0; i < instructions.size(); ++i) {
        if (!instructions[i].labelDef.empty()) {
            if (symbolTable.find(instructions[i].labelDef) != symbolTable.end()) {
                throw std::runtime_error("Duplicate label definition: " + instructions[i].labelDef);
            }
            symbolTable[instructions[i].labelDef] = i;
        }
    }

    for (auto& inst : instructions) {
        if (inst.opcode == Opcode::JMP || inst.opcode == Opcode::JMPZ) {
            if (symbolTable.find(inst.label) == symbolTable.end()) {
                throw std::runtime_error("Undefined label reference: " + inst.label);
            }
            inst.jumpAddress = symbolTable[inst.label];
        }
    }
}
