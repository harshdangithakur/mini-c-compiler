
#include "ast.h"
#include <iostream>

// Recursively prints an expression tree with indentation.
void printExpression(const Expr* expr, int indent) {

    if (expr == nullptr) {
        return;
    }

    std::string spacing(indent, ' ');

    // Number and variable nodes are leaf nodes.
    if (expr->type == ExprType::NUMBER) {
        std::cout << spacing << "NUMBER: " << expr->value << '\n';
    }
    else if (expr->type == ExprType::VARIABLE) {
        std::cout << spacing << "VARIABLE: " << expr->value << '\n';
    }

    // A binary node has two child expressions.
    else if (expr->type == ExprType::BINARY) {
        std::cout << spacing << "BINARY: " << expr->value << '\n';

        // .get() accesses the child pointer without transferring ownership.
        printExpression(expr->left.get(), indent + 4);
        printExpression(expr->right.get(), indent + 4);
    }
}

// Prints a statement node and its associated expression.
void printStatement(const Stmt* stmt, int indent) {

    if (stmt == nullptr) {
        return;
    }

    std::string spacing(indent, ' ');

    // Declaration statements store a variable name and an expression.
    if (stmt->type == StmtType::DECLARATION) {
        std::cout << spacing << "DECLARATION: "
                  << stmt->name << '\n';

        printExpression(stmt->expression.get(), indent + 4);
    }

    // Print statements store an expression to be evaluated and displayed.
    else if (stmt->type == StmtType::PRINT) {
        std::cout << spacing << "PRINT\n";

        printExpression(stmt->expression.get(), indent + 4);
    }
}
