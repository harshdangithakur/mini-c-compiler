
#include "parser.h"
#include <stdexcept>

Parser::Parser(const std::vector<Token>& tokens)
    : tokens(tokens) {}

const Token& Parser::peek() const {
    return tokens[current];
}

bool Parser::check(TokenType type) const {
    return peek().type == type;
}

const Token& Parser::advance() {
    const Token& token = peek();

    if (!check(TokenType::END_OF_FILE)) {
        current++;
    }

    return token;
}

const Token& Parser::consume(TokenType type, const std::string& message) {
    if (check(type)) {
        return advance();
    }

    throw std::runtime_error(message);
}
