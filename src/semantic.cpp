
#include "semantic.h"
#include <stdexcept>
#include <string>

void SemanticAnalyzer::analyzeExpression(const Expr* expr) {

    if (expr == nullptr) {
        return;
    }

    if (expr->type == ExprType::NUMBER) {
        return;
    }

    if (expr->type == ExprType::VARIABLE) {

        if (variables.find(expr->value) == variables.end()) {

            throw std::runtime_error(
                "Semantic Error at line " +
                std::to_string(expr->line) +
                ", column " +
                std::to_string(expr->column) +
                ": Undefined variable: " + expr->value
            );
        }

        return;
    }

    if (expr->type == ExprType::BINARY) {
        analyzeExpression(expr->left.get());
        analyzeExpression(expr->right.get());
    }
}


// ANALYZE STATEMENTS
void SemanticAnalyzer::analyzeStatement(const Stmt* stmt) {

    if (stmt->type == StmtType::DECLARATION) {

        if (variables.find(stmt->name) != variables.end()) {

            throw std::runtime_error(
                "Semantic Error at line " +
                std::to_string(stmt->line) +
                ", column " +
                std::to_string(stmt->column) +
                ": Duplicate variable: " + stmt->name
            );
        }

        analyzeExpression(stmt->expression.get());

        variables.insert(stmt->name);
    }

    else if (stmt->type == StmtType::PRINT) {
        analyzeExpression(stmt->expression.get());
    }
}


// ANALYZE COMPLETE PROGRAM
void SemanticAnalyzer::analyze(
    const std::vector<std::unique_ptr<Stmt>>& statements
) {
    variables.clear();

    for (const auto& stmt : statements) {
        analyzeStatement(stmt.get());
    }
}
