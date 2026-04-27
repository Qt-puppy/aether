#pragma once

#include "isa.hpp"
#include <vector>

class Linker {
public:
    static void link(std::vector<Instruction>& instructions);
};
