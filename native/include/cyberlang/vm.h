#ifndef CYBERLANG_VM_H
#define CYBERLANG_VM_H
#include <string>
#include <vector>
namespace cyberlang {
enum class OpCode {
    PushNumber, Add, Subtract, Multiply, Divide, Negate, Print, Halt
};
struct Instruction {
    OpCode op;
    double number;
    unsigned int line;
    Instruction(OpCode code, double value = 0.0, unsigned int sourceLine = 0)
        : op(code), number(value), line(sourceLine) {}
};
struct VmResult {
    bool success;
    std::string message;
    VmResult(bool ok, const std::string& text) : success(ok), message(text) {}
};
class VirtualMachine {
public:
    VmResult run(const std::vector<Instruction>& code);
    void reset();
private:
    std::vector<double> stack_;
    bool pop(double& value);
};
}
#endif
