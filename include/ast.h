#ifndef AST_H
#define AST_H

#include <string>
#include <memory>

// Defines the different kinds of expression nodes.
enum class ExprType {
    NUMBER,     // Integer literal, e.g. 42
    VARIABLE,   // Variable reference, e.g. age
    BINARY      // Binary operation, e.g. age + 10
};

// Represents one node in the Abstract Syntax Tree.
struct Expr {
    ExprType type;
    std::string value;

    // Child expressions used by binary operations.
    std::unique_ptr<Expr> left;
    std::unique_ptr<Expr> right;

    int column = 1;
    int line = 1;
};

//Recognize staements
enum class StmtType {
    DECLARATION,
    PRINT
};

struct Stmt {
    StmtType type;
    std::string name;
    std::unique_ptr<Expr> expression;

    int line = 1;
    int column = 1;
};

void printExpression(const Expr* expr, int indent = 0);
void printStatement(const Stmt* stmt, int indent = 0);

#endif
