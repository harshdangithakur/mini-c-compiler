
#include <iostream>
#include "lexer.h"
#include "parser.h"
#include "ast.h"
#include "semantic.h"

int main() {

    std::string source = R"(
    let age = 21;
    let age = 30;
)";

    // Step 1: Convert source code into tokens.
    std::vector<Token> tokens = tokenize(source);

    // Step 2: Create the parser and parse the complete program.
    Parser parser(tokens);
    auto statements = parser.parseProgram();

    SemanticAnalyzer analyzer;
    analyzer.analyze(statements);

    std::cout << "Semantic analysis successful!\n";

    std::cout << "Parsing successful!\n";
    std::cout << "Total statements: " << statements.size() << '\n';

    // Step 3: Display the Abstract Syntax Tree.
    std::cout << "\n===== ABSTRACT SYNTAX TREE =====\n";

    for (const auto& stmt : statements) {
        printStatement(stmt.get());
    }

    return 0;
}
