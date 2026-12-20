#include <iostream>
#include "lexer.h"

int main() {
    std::string source = "let age = 21 + 5;";

    std::vector<Token> tokens = tokenize(source);

    for (const Token& token : tokens) {
        std::cout << tokenTypeName(token.type)
                  << " : " << token.value << '\n';
    }

    return 0;
}