#pragma once

#include <iostream>

#include "Expr.hpp"

struct Print;
struct Var;
struct Block;
struct If;
struct While;

using Stmt = std::variant<Print, Var, Expr, Block, If, While>;

// a node containing the details of a variable declaration statement
struct Var
{
    Token name;
    Expr *valueExpr;
};

// a node containing the details of an expression to print out once evaluated
struct Print
{
    Expr *expr;
};

struct Block
{
    std::vector<Stmt *> statements;
};

struct If
{
    Expr *condition;
    Stmt *body;
};

struct While
{
    Expr *condition;
    Stmt *body;
};