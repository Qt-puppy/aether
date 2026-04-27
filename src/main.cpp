#include "../include/assembler.hpp"
#include "../include/linker.hpp"
#include "../include/vm.hpp"
#include <iostream>
#include <string>
#include <stdexcept>

int main() {
    std::string source = R"(
        LOAD R0 10    ; Load 10 into R0
        LOAD R1 1     ; Load 1 into R1 for subtraction
        LOOP:
        JMPZ R0 END   ; If R0 is 0, jump to END
        SUB R0 R1     ; Subtract R1 from R0
        JMP LOOP      ; Jump back to LOOP
        END:
        HALT          ; Stop execution
    )";

    try {
        std::cout << "Assembling program..." << std::endl;
        std::vector<Instruction> program = Assembler::assemble(source);

        std::cout << "Linking program..." << std::endl;
        Linker::link(program);

        std::cout << "Executing program..." << std::endl;
        VM vm;
        vm.run(program);

        std::cout << "Execution completed successfully!" << std::endl;
        std::cout << "Final state of R0: " << vm.getRegister(0) << std::endl;
        std::cout << "Final state of R1: " << vm.getRegister(1) << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
