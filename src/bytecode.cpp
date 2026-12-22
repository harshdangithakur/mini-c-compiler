#include "bytecode_generator.h"

void BytecodeGenerator::generateExpression(const Expr* expr) {
    if (expr->type == ExprType::NUMBER) {
        instructions.push_back({OpCode::PUSH, expr->value});
    }

    else if (expr->type == ExprType::VARIABLE) {
        instructions.push_back({OpCode::LOAD, expr->value});
    }

    else if (expr->type == ExprType::BINARY) {
        generateExpression(expr->left.get());
        generateExpression(expr->right.get());

        if (expr->value == "+") {
            instructions.push_back({OpCode::ADD, ""});
        }
        else if (expr->value == "-") {
            instructions.push_back({OpCode::SUB, ""});
        }
        else if (expr->value == "*") {
            instructions.push_back({OpCode::MUL, ""});
        }
        else if (expr->value == "/") {
            instructions.push_back({OpCode::DIV, ""});
        }
    }
}

void BytecodeGenerator::generateStatement(const Stmt* stmt) {
    if (stmt->type == StmtType::DECLARATION) {
        generateExpression(stmt->expression.get());

        instructions.push_back({OpCode::STORE, stmt->name});
    }

    else if (stmt->type == StmtType::PRINT) {
        generateExpression(stmt->expression.get());

        instructions.push_back({OpCode::PRINT, ""});
    }
}

//main generator
std::vector<Instruction> BytecodeGenerator::generate(
    const std::vector<std::unique_ptr<Stmt>>& statements
) {
    instructions.clear(); //reset before generating

    for (const auto& stmt : statements) {
        generateStatement(stmt.get());
    }

    return instructions;
}


std::string opcodeName(OpCode opcode) {
    switch (opcode) {
        case OpCode::PUSH: return "PUSH";
        case OpCode::LOAD: return "LOAD";
        case OpCode::STORE: return "STORE";
        case OpCode::ADD: return "ADD";
        case OpCode::SUB: return "SUB";
        case OpCode::MUL: return "MUL";
        case OpCode::DIV: return "DIV";
        case OpCode::PRINT: return "PRINT";
    }

    return "UNKNOWN";
}