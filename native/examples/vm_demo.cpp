#include "cyberlang/vm.h"
#include <iostream>
#include <vector>
int main() {
    std::vector<cyberlang::Instruction> code;
    code.push_back(cyberlang::Instruction(cyberlang::OpCode::PushNumber, 10));
    code.push_back(cyberlang::Instruction(cyberlang::OpCode::PushNumber, 20));
    code.push_back(cyberlang::Instruction(cyberlang::OpCode::Add));
    code.push_back(cyberlang::Instruction(cyberlang::OpCode::PushNumber, 2));
    code.push_back(cyberlang::Instruction(cyberlang::OpCode::Multiply));
    code.push_back(cyberlang::Instruction(cyberlang::OpCode::Print));
    code.push_back(cyberlang::Instruction(cyberlang::OpCode::Halt));
    cyberlang::VirtualMachine vm;
    const cyberlang::VmResult result = vm.run(code);
    if (!result.success) {
        std::cerr << "CyberVM error: " << result.message << std::endl;
        return 1;
    }
    return 0;
}
