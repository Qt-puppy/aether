#pragma once

#include "isa.hpp"
#include <vector>
#include <cstdint>

class VM {
    std::vector<int> registers;
    std::vector<uint8_t> memory;
    int pc;

public:
    VM();
    void run(const std::vector<Instruction>& program);
    
    int getRegister(int index) const;
    uint8_t getMemory(int address) const;
};
