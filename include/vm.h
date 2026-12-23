#ifndef VM_H
#define VM_H

#include "bytecode.h"
#include <vector>
#include <unordered_map>
#include <string>

class VirtualMachine {
private:
    std::vector<int> stack;
    std::unordered_map<std::string, int> variables;
    void requireStackSize(int count);
public:
    void execute(const std::vector<Instruction>& instructions);
   
};

#endif