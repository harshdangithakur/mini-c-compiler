
#ifndef TOKEN_H
#define TOKEN_H

#include <string>

enum class TokenType {
    LET,
    IDENTIFIER,
    NUMBER,
    PLUS,
    MINUS,
    MULTIPLY,
    DIVIDE,
    EQUAL,
    SEMICOLON,
    PRINT,
    LEFT_PAREN,
    RIGHT_PAREN,
    END_OF_FILE
};

struct Token {
    TokenType type;
    std::string value;
    int line = 1;
    int column = 1;
};

#endif
