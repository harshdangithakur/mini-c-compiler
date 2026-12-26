#include "lexer.h"
#include <cctype>
#include <stdexcept>
#include <string>

std::vector<Token> tokenize(const std::string& source) {
    std::vector<Token> tokens;

    int i = 0;
    int line = 1;
    int column = 1;

    while (i < source.size()) {
        char c = source[i];

        int startLine = line;
        int startColumn = column;

        if (c == '\n') {
            line++;
            column = 1;
            i++;
        }
        else if (std::isspace(static_cast<unsigned char>(c))) {
            column++;
            i++;
        }
        else if (std::isdigit(static_cast<unsigned char>(c))) {
            std::string number;

            while (i < source.size() &&
                   std::isdigit(static_cast<unsigned char>(source[i]))) {
                number += source[i];
                i++;
                column++;
            }

            tokens.push_back({
                TokenType::NUMBER, number, startLine, startColumn
            });
        }
        else if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
            std::string word;

            while (i < source.size() &&
                   (std::isalnum(static_cast<unsigned char>(source[i])) ||
                    source[i] == '_')) {
                word += source[i];
                i++;
                column++;
            }

            if (word == "let") {
                tokens.push_back({
                    TokenType::LET, word, startLine, startColumn
                });
            }
    
            else if (word == "print") {
                tokens.push_back({
                    TokenType::PRINT, word, startLine, startColumn
                });
            }
            else if(word == "true") {
                tokens.push_back({TokenType::TRUE, word, startLine, startColumn});
            }
            else if(word == "false"){
                tokens.push_back({TokenType::FALSE, word, startLine, startColumn});
            }
            else {
                tokens.push_back({
                    TokenType::IDENTIFIER, word, startLine, startColumn
                });
            }
        }
        else {
            TokenType type;
            std::string value(1,c);

            switch (c) {
                case '+': type = TokenType::PLUS; break;
                case '-': type = TokenType::MINUS; break;
                case '*': type = TokenType::MULTIPLY; break;
                case '/': type = TokenType::DIVIDE; break;
                case ';': type = TokenType::SEMICOLON; break;
                case '(': type = TokenType::LEFT_PAREN; break;
                case ')': type = TokenType::RIGHT_PAREN; break;

                case '=':
                    if(i + 1 < source.size() && source[i+1] == '='){
                        type = TokenType::EQUAL_EQUAL;
                        value = "==";
                        i++;
                        column++;
                    }
                    else{
                        type = TokenType::EQUAL;
                    }
                        break;
                    
                case '<':
                    if(i + 1 < source.size() && source[i+1] == '='){
                        type = TokenType::LESS_EQUAL;
                        value = "<=";
                        i++;
                        column++;
                    }
                    else{
                        type = TokenType::LESS;
                    }
                        break;
                    
                case '>':
                    if(i + 1 < source.size() && source[i+1] == '='){
                        type = TokenType::GREATER_EQUAL;
                        value = ">=";
                        i++;
                        column++;
                    }
                    else{
                        type = TokenType::GREATER;
                    }
                        break;

                    
                case '!':
                    if(i + 1 < source.size() && source[i+1] == '='){
                        type = TokenType::NOT_EQUAL;
                        value = "!=";
                        i++;
                        column++;
                    }
                    else{
                        type = TokenType::LOGICAL_NOT;
                    }
                        break;
                    
                case '&':
                    if(i + 1 < source.size() && source[i+1] == '&'){
                        type = TokenType::LOGICAL_AND;
                        value = "&&";
                        i++;
                    }
                    

                default:
                    throw std::runtime_error(
                        "Line " + std::to_string(line) +
                        ", Column " + std::to_string(column) +
                        ": Invalid character '" + c + "'"
                    );
            }

            tokens.push_back({
                type, std::string(1, c), startLine, startColumn
            });

            i++;
            column++;
        }
    }

    tokens.push_back({
        TokenType::END_OF_FILE, "", line, column
    });

    return tokens;
}

std::string tokenTypeName(TokenType type) {
    switch (type) {
        case TokenType::LET: return "LET";
        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::NUMBER: return "NUMBER";
        case TokenType::PLUS: return "PLUS";
        case TokenType::MINUS: return "MINUS";
        case TokenType::MULTIPLY: return "MULTIPLY";
        case TokenType::DIVIDE: return "DIVIDE";
        case TokenType::EQUAL: return "EQUAL";
        case TokenType::SEMICOLON: return "SEMICOLON";
        case TokenType::PRINT: return "PRINT";
        case TokenType::LEFT_PAREN: return "LEFT_PAREN";
        case TokenType::RIGHT_PAREN: return "RIGHT_PAREN";
        case TokenType::END_OF_FILE: return "END_OF_FILE";
    }

    return "UNKNOWN";
}
