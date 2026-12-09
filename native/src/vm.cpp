#include "cyberlang/vm.h"
#include <iostream>
#include <sstream>
namespace cyberlang {
void VirtualMachine::reset() { stack_.clear(); }
bool VirtualMachine::pop(double& value) {
    if (stack_.empty()) return false;
    value = stack_.back();
    stack_.pop_back();
    return true;
}
VmResult VirtualMachine::run(const std::vector<Instruction>& code) {
    reset();
    for (std::size_t ip = 0; ip < code.size(); ++ip) {
        const Instruction& instruction = code[ip];
        double right = 0.0, left = 0.0;
        switch (instruction.op) {
        case OpCode::PushNumber:
            stack_.push_back(instruction.number);
            break;
        case OpCode::Add:
        case OpCode::Subtract:
        case OpCode::Multiply:
        case OpCode::Divide:
            if (!pop(right) || !pop(left)) {
                std::ostringstream message;
                message << "Stack underflow at instruction " << ip;
                return VmResult(false, message.str());
            }
            if (instruction.op == OpCode::Add) stack_.push_back(left + right);
            else if (instruction.op == OpCode::Subtract) stack_.push_back(left - right);
            else if (instruction.op == OpCode::Multiply) stack_.push_back(left * right);
            else {
                if (right == 0.0) return VmResult(false, "Division by zero.");
                stack_.push_back(left / right);
            }
            break;
        case OpCode::Negate:
            if (!pop(left)) return VmResult(false, "Stack underflow in NEGATE.");
            stack_.push_back(-left);
            break;
        case OpCode::Print:
            if (!pop(left)) return VmResult(false, "Stack underflow in PRINT.");
            std::cout << left << std::endl;
            break;
        case OpCode::Halt:
            return VmResult(true, "Execution completed.");
        }
    }
    return VmResult(true, "Execution completed (end of bytecode).");
}
}
