#ifndef BYTECODE_H
#define BYTECODE_H

#include <string>

enum class OpCode {
    PUSH,
    LOAD,
    STORE,
    ADD,
    SUB,
    MUL,
    DIV,
    PRINT
};

struct Instruction {
    OpCode opcode;
    std::string operand;
};

std::string opcodeName(OpCode opcode);

#endif