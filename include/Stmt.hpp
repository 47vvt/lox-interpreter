#pragma once

#include <iostream>

#include "Expr.hpp"

struct Print;
struct Var;

using Stmt = std::variant<Print, Var, Expr>;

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