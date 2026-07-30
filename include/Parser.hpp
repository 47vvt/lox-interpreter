
#pragma once

#include <vector>
#include <initializer_list>
#include <iterator>

#include "Token.hpp"
#include "Expr.hpp"

class Parser
{
public:
    // moves the tokens vector into parser
    Parser(std::vector<Token> &tokens);

    Expr *parse();

private:
    const std::vector<Token> tokens_;

    std::vector<Token>::const_iterator it_;

    // checks if the current token matches any of the arg token types
    bool match(std::initializer_list<TokenType> tokenTypes);

    const Token &peek();

    bool isAtEnd();

    const Token &consume();

    const Token &previous();

    Expr *equality();
    Expr *comparison();
    Expr *term();
    Expr *factor();
    Expr *unary();
    Expr *primary();
    Expr *expression();
};