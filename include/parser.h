#ifndef PARSER_H
#define PARSER_H

#include "token.h"
#include <vector>
#include <string>

class Parser {
private:
    std::vector<Token> tokens;
    int current = 0;

    const Token& peek() const;
    const Token& advance() const;
    bool check(TokenType type) const;
    const Token& consume(TokenType type, const std::string& message);

public:
    Parser(const std::vector<Token>& tokens);
};

#endif
