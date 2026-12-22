#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"
#include <unordered_set>
#include <string>
#include <vector>

class SemanticAnalyzer {
private:
    std::unordered_set<std::string> variables;
    void analyzeExpression(const Expr* expr);
    void analyzeStatement(const Stmt* stmt);

public:
    void analyze(const std::vector<std::unique_ptr<Stmt>>& statements);
};

#endif