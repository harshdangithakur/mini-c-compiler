#include "lexer.h"
#include <cctype>
#include <stdexcept>

std::vector<Token> tokenize(const std::string& source) {
    std::vector<Token> tokens;
    int i = 0;

    while (i < source.size()) {
        char c = source[i];

        if (std::isspace(static_cast<unsigned char>(c))) {
            i++;
        }
        else if (std::isdigit(static_cast<unsigned char>(c))) {
            std::string number;

            while (i < source.size() &&
                   std::isdigit(static_cast<unsigned char>(source[i]))) {
                number += source[i];
                i++;
            }

            tokens.push_back({TokenType::NUMBER, number});
        }
        else if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
            std::string word;

            while (i < source.size() &&
                   (std::isalnum(static_cast<unsigned char>(source[i])) ||
                    source[i] == '_')) {
                word += source[i];
                i++;
            }

            if (word == "let") {
                tokens.push_back({TokenType::LET, word});
            }
            else if (word == "print") {
                tokens.push_back({TokenType::PRINT, word});
            }
            else {
                tokens.push_back({TokenType::IDENTIFIER, word});
            }
        }
        else {
            switch (c) {
                case '+': tokens.push_back({TokenType::PLUS, "+"}); break;
                case '-': tokens.push_back({TokenType::MINUS, "-"}); break;
                case '*': tokens.push_back({TokenType::MULTIPLY, "*"}); break;
                case '/': tokens.push_back({TokenType::DIVIDE, "/"}); break;
                case '=': tokens.push_back({TokenType::EQUAL, "="}); break;
                case ';': tokens.push_back({TokenType::SEMICOLON, ";"}); break;
                case '(': tokens.push_back({TokenType::LEFT_PAREN, "("}); break;
                case ')': tokens.push_back({TokenType::RIGHT_PAREN,")"}); break;
                default: throw std::runtime_error("Invalid character");
            }

            i++;
        }
    }

    tokens.push_back({TokenType::END_OF_FILE, ""});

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