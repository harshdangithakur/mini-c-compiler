#include "semantic.h"
#include <stdexcept>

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
                "Undefined variable: " + expr->value
            );
        }
        return;
    }

    if (expr->type == ExprType::BINARY) {
        analyzeExpression(expr->left.get());
        analyzeExpression(expr->right.get());
    }
}

//for print and declaration
void SemanticAnalyzer::analyzeStatement(const Stmt* stmt) {
    if (stmt->type == StmtType::DECLARATION) {

        if (variables.find(stmt->name) != variables.end()) {
            throw std::runtime_error(
                "Duplicate variable: " + stmt->name
            );
        }

        analyzeExpression(stmt->expression.get());

        variables.insert(stmt->name);
    }

    else if (stmt->type == StmtType::PRINT) {
        analyzeExpression(stmt->expression.get());
    }
}


void SemanticAnalyzer::analyze(
    const std::vector<std::unique_ptr<Stmt>>& statements
) {
    for (const auto& stmt : statements) {
        analyzeStatement(stmt.get());
    }
}