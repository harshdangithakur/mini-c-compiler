    #ifndef PARSER_H
    #define PARSER_H

    #include "token.h"
    #include <vector>
    #include <string>
    #include "ast.h"
    #include <memory>

    class Parser {
    private:
        std::vector<Token> tokens;
        int current = 0;

        const Token& peek() const;
        const Token& advance();
        bool check(TokenType type) const;
        const Token& consume(TokenType type, const std::string& message);

        std::unique_ptr<Expr> parseFactor(); // for num var and parenthesis
        std::unique_ptr<Expr> parseExpression(); // for + -
        std::unique_ptr<Expr> parseTerm(); // for * /

        std::unique_ptr<Stmt> parseDeclaration(); 
        std::unique_ptr<Stmt> parsePrintStatement();
        std::unique_ptr<Stmt> parseStatement();
        
        public:
        Parser(const std::vector<Token>& tokens);
        std::vector<std::unique_ptr<Stmt>> parseProgram();
    };

    #endif
