
#include "vm.h"
#include <iostream>
#include <stdexcept>

void VirtualMachine::requireStackSize(int count) {
    if (stack.size() < count) {
        throw std::runtime_error("Stack underflow");
    }
}

void VirtualMachine::execute(
    const std::vector<Instruction>& instructions
) {
    stack.clear();
    variables.clear();
    
    for (const auto& instruction : instructions) {
        switch (instruction.opcode) {

            case OpCode::PUSH: {
                int value = std::stoi(instruction.operand);
                stack.push_back(value);
                break;
            }

            case OpCode::LOAD: {
                auto it = variables.find(instruction.operand);

                if (it == variables.end()) {
                    throw std::runtime_error(
                        "Undefined variable: " + instruction.operand
                    );
                }

                stack.push_back(it->second);
                break;
            }

            case OpCode::STORE: {
                requireStackSize(1);

                int value = stack.back();
                stack.pop_back();

                variables[instruction.operand] = value;
                break;
            }

            case OpCode::ADD: {
                requireStackSize(2);

                int right = stack.back();
                stack.pop_back();

                int left = stack.back();
                stack.pop_back();

                stack.push_back(left + right);
                break;
            }

            case OpCode::SUB: {
                requireStackSize(2);

                int right = stack.back();
                stack.pop_back();

                int left = stack.back();
                stack.pop_back();

                stack.push_back(left - right);
                break;
            }

            case OpCode::MUL: {
                requireStackSize(2);

                int right = stack.back();
                stack.pop_back();

                int left = stack.back();
                stack.pop_back();

                stack.push_back(left * right);
                break;
            }

            case OpCode::DIV: {
                requireStackSize(2);

                int right = stack.back();
                stack.pop_back();

                int left = stack.back();
                stack.pop_back();

                if (right == 0) {
                    throw std::runtime_error("Division by zero");
                }

                stack.push_back(left / right);
                break;
            }

            case OpCode::PRINT: {
                requireStackSize(1);

                std::cout << stack.back() << '\n';
                stack.pop_back();
                break;
            }
        }
    }
}
