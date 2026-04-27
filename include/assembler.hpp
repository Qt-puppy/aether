#pragma once

#include "isa.hpp"
#include <vector>
#include <string>

class Assembler {
public:
    static std::vector<Instruction> assemble(const std::string& source);
};
