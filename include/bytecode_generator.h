#ifndef BYTECODE_GENERATOR_H
#define BYTECODE_GENERATOR_H

#include "ast.h"
#include "bytecode.h"
#include <vector>

class BytecodeGenerator {
private:
    std::vector<Instruction> instructions;

    void generateExpression(const Expr* expr);
    void generateStatement(const Stmt* stmt);

public:
    std::vector<Instruction> generate(
        const std::vector<std::unique_ptr<Stmt>>& statements
    );
};

#endif