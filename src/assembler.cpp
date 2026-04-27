#include "../include/assembler.hpp"
#include <sstream>
#include <stdexcept>
#include <cctype>
#include <algorithm>

static std::string toUpper(std::string str) {
    std::transform(str.begin(), str.end(), str.begin(), ::toupper);
    return str;
}

static int parseReg(const std::string& str) {
    if (str.empty() || (str[0] != 'R' && str[0] != 'r')) {
        throw std::runtime_error("Invalid register format: " + str);
    }
    int reg = std::stoi(str.substr(1));
    if (reg < 0 || reg >= 8) {
        throw std::runtime_error("Register out of bounds: " + str);
    }
    return reg;
}

std::vector<Instruction> Assembler::assemble(const std::string& source) {
    std::vector<Instruction> instructions;
    std::istringstream stream(source);
    std::string line;
    std::string pendingLabelDef = "";

    while (std::getline(stream, line)) {
        auto commentPos = line.find(';');
        if (commentPos != std::string::npos) {
            line = line.substr(0, commentPos);
        }

        std::istringstream lineStream(line);
        std::string token;
        
        if (!(lineStream >> token)) {
            continue;
        }

        if (token.back() == ':') {
            token.pop_back();
            pendingLabelDef = token;
            if (!(lineStream >> token)) {
                continue;
            }
        }

        token = toUpper(token);
        Instruction inst;
        if (!pendingLabelDef.empty()) {
            inst.labelDef = pendingLabelDef;
            pendingLabelDef = "";
        }

        if (token == "LOAD") {
            inst.opcode = Opcode::LOAD;
            std::string regStr, immStr;
            lineStream >> regStr >> immStr;
            inst.reg1 = parseReg(regStr);
            inst.immediate = std::stoi(immStr);
        } else if (token == "STORE") {
            inst.opcode = Opcode::STORE;
            std::string regStr, addrStr;
            lineStream >> regStr >> addrStr;
            inst.reg1 = parseReg(regStr);
            inst.immediate = std::stoi(addrStr);
        } else if (token == "ADD") {
            inst.opcode = Opcode::ADD;
            std::string reg1Str, reg2Str;
            lineStream >> reg1Str >> reg2Str;
            inst.reg1 = parseReg(reg1Str);
            inst.reg2 = parseReg(reg2Str);
        } else if (token == "SUB") {
            inst.opcode = Opcode::SUB;
            std::string reg1Str, reg2Str;
            lineStream >> reg1Str >> reg2Str;
            inst.reg1 = parseReg(reg1Str);
            inst.reg2 = parseReg(reg2Str);
        } else if (token == "JMP") {
            inst.opcode = Opcode::JMP;
            lineStream >> inst.label;
        } else if (token == "JMPZ") {
            inst.opcode = Opcode::JMPZ;
            std::string regStr;
            lineStream >> regStr >> inst.label;
            inst.reg1 = parseReg(regStr);
        } else if (token == "HALT") {
            inst.opcode = Opcode::HALT;
        } else {
            throw std::runtime_error("Unknown opcode: " + token);
        }
        instructions.push_back(inst);
    }
    
    if (!pendingLabelDef.empty()) {
        Instruction inst;
        inst.opcode = Opcode::HALT;
        inst.labelDef = pendingLabelDef;
        instructions.push_back(inst);
    }

    return instructions;
}
