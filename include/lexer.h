#ifndef LEXER_H
#define LEXER_H

#include "token.h"
#include <string>
#include <vector>

std::vector<Token> tokenize(const std :: string & source);
std::string tokenTypeName(TokenType type);

#endif