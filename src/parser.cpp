
#include "parser.h"
#include <stdexcept>
#include <utility>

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

//PARSE FACTOR IMPLEMENTATION
std::unique_ptr<Expr> Parser::parseFactor() {
    
    //Numbers are lead node in AST
    if (check(TokenType::NUMBER)) {
        Token token = advance();

        auto expr = std::make_unique<Expr>();
        expr->type = ExprType::NUMBER;
        expr->value = token.value;

        return expr;
    }

    //Identifiers become Variable-Reference nodes.
    if (check(TokenType::IDENTIFIER)) {
        Token token = advance();

        auto expr = std::make_unique<Expr>();
        expr->type = ExprType::VARIABLE;
        expr->value = token.value;

        return expr;
    }


     if (check(TokenType::LEFT_PAREN)) {
        advance();

        auto expr = parseExpression();

        consume(TokenType::RIGHT_PAREN, "Expected ')' after expression");

        return expr;
    }

    throw std::runtime_error("Expected a number, variable, or '('");
}


//PARSE TERM IMPLEMENTATION
std::unique_ptr<Expr> Parser::parseTerm() {

    auto expr = parseFactor(); //does not need args encapsulation

    while (check(TokenType::MULTIPLY) ||
           check(TokenType::DIVIDE)) {

        Token op = advance();

        auto right = parseFactor();

        auto binary = std::make_unique<Expr>();
        binary->type = ExprType::BINARY;
        binary->value = op.value;
        binary->left = std::move(expr); //transfer ownership from exp 
        binary->right = std::move(right);

        expr = std::move(binary);
    }

    return expr;
}


//PARSE EXPRESSION IMPLEMENTATION
std::unique_ptr<Expr> Parser::parseExpression() {

    auto expr = parseTerm();  //it calls parse term to create 

    while (check(TokenType::PLUS) ||
           check(TokenType::MINUS)) {

        Token op = advance();

        auto right = parseTerm();

        auto binary = std::make_unique<Expr>();
        binary->type = ExprType::BINARY;
        binary->value = op.value;
        binary->left = std::move(expr);
        binary->right = std::move(right);

        expr = std::move(binary);
    }

    return expr;
}

//Declaration checking let identifier = exp;
std::unique_ptr<Stmt> Parser::parseDeclaration() {

    consume(TokenType::LET, "Expected 'let'");

    Token name = consume(TokenType::IDENTIFIER,
                         "Expected variable name");

    consume(TokenType::EQUAL, "Expected '=' after variable name");

    auto expr = parseExpression();

    consume(TokenType::SEMICOLON, "Expected ';' after declaration");

    auto stmt = std::make_unique<Stmt>();

    stmt->type = StmtType::DECLARATION;
    stmt->name = name.value;
    stmt->expression = std::move(expr);

    return stmt;
}

//check print stament print(exp);
std::unique_ptr<Stmt> Parser::parsePrintStatement() {

    consume(TokenType::PRINT, "Expected 'print'");

    consume(TokenType::LEFT_PAREN, "Expected '(' after print");

    auto expr = parseExpression();

    consume(TokenType::RIGHT_PAREN, "Expected ')' after expression");

    consume(TokenType::SEMICOLON, "Expected ';' after print statement");

    auto stmt = std::make_unique<Stmt>();

    stmt->type = StmtType::PRINT;
    stmt->expression = std::move(expr);

    return stmt;
}

//checks which one to run
std::unique_ptr<Stmt> Parser::parseStatement() {

    if (check(TokenType::LET)) {
        return parseDeclaration();
    }

    if (check(TokenType::PRINT)) {
        return parsePrintStatement();
    }

    throw std::runtime_error("Expected a declaration or print statement");
}

//parse multiple statements
std::vector<std::unique_ptr<Stmt>> Parser::parseProgram() {

    std::vector<std::unique_ptr<Stmt>> statements;

    while (!check(TokenType::END_OF_FILE)) {
        statements.push_back(parseStatement());
    }

    return statements;
}