#include "../include/vm.hpp"
#include <stdexcept>

VM::VM() : registers(8, 0), memory(256, 0), pc(0) {}

void VM::run(const std::vector<Instruction>& program) {
    pc = 0;
    while (pc >= 0 && pc < program.size()) {
        const Instruction& inst = program[pc];
        
        switch (inst.opcode) {
            case Opcode::LOAD:
                registers[inst.reg1] = inst.immediate;
                pc++;
                break;
            case Opcode::STORE:
                if (inst.immediate < 0 || inst.immediate >= 256) {
                    throw std::runtime_error("Memory access out of bounds");
                }
                memory[inst.immediate] = static_cast<uint8_t>(registers[inst.reg1] & 0xFF);
                pc++;
                break;
            case Opcode::ADD:
                registers[inst.reg1] += registers[inst.reg2];
                pc++;
                break;
            case Opcode::SUB:
                registers[inst.reg1] -= registers[inst.reg2];
                pc++;
                break;
            case Opcode::JMP:
                pc = inst.jumpAddress;
                break;
            case Opcode::JMPZ:
                if (registers[inst.reg1] == 0) {
                    pc = inst.jumpAddress;
                } else {
                    pc++;
                }
                break;
            case Opcode::HALT:
                return;
        }
    }
}

int VM::getRegister(int index) const {
    if (index < 0 || index >= 8) throw std::runtime_error("Invalid register index");
    return registers[index];
}

uint8_t VM::getMemory(int address) const {
    if (address < 0 || address >= 256) throw std::runtime_error("Invalid memory address");
    return memory[address];
}
