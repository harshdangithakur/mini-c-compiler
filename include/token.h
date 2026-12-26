
#ifndef TOKEN_H
#define TOKEN_H

#include <string>

enum class TokenType {
    LET,
    IDENTIFIER,
    NUMBER,

    //ARITHMETIC OPERATORS
    PLUS,
    MINUS,
    MULTIPLY,
    DIVIDE,
    EQUAL,

    
    SEMICOLON,
    PRINT,
    LEFT_PAREN,
    RIGHT_PAREN,
    END_OF_FILE,

    //COMPARISON OPERATORS
    GREATER,
    LESS,
    GREATER_EQUAL,
    LESS_EQUAL,
    EQUAL_EQUAL,
    NOT_EQUAL,

    //LOGICAL OPERATORS
    LOGICAL_AND,
    LOGICAL_OR,
    LOGICAL_NOT,

    //BOOLEAN KEYWORDS
    TRUE,
    FALSE,


};

struct Token {
    TokenType type;
    std::string value;
    int line = 1;
    int column = 1;
};

#endif
