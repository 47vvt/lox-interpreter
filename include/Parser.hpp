
#pragma once

#include <vector>
#include <initializer_list>
#include <iterator>
#include <variant>
#include <unordered_map>

#include "Utils.hpp"
#include "Token.hpp"
#include "Expr.hpp"
#include "Stmt.hpp"

class Parser
{
public:
    // moves the tokens vector into parser
    Parser(std::vector<Token> &tokens);

    std::vector<Stmt *> parse();

private:
    const std::vector<Token> tokens_;

    std::vector<Token>::const_iterator it_;

    // checks if the current token matches any of the arg token types
    bool match(std::initializer_list<TokenType> tokenTypes);

    bool match(std::initializer_list<TokenType> tokenTypes, const std::string &errMsg);

    const Token &peek();

    bool isAtEnd();

    const Token &consume();

    const Token &previous();

    Stmt *block();
    Stmt *declaration();
    Stmt *variableDeclaration();
    Stmt *statement();
    Stmt *printStmt();
    Stmt *ifStmt();
    Stmt *whileStmt();
    Stmt *forStmt();
    Stmt *exprStmt();
    std::vector<Stmt *> program();

    Expr *operatorOr();
    Expr *operatorAnd();
    Expr *assignment();
    Expr *equality();
    Expr *comparison();
    Expr *term();
    Expr *factor();
    Expr *unary();
    Expr *primary();
    Expr *expression();
};