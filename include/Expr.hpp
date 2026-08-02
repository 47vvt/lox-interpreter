
#pragma once

#include <variant>

#include "Token.hpp"

// forward declarations for variant declaration
struct Grouping;
struct Binary;
struct Unary;
struct Literal;
struct Variable;
struct Logical;

using Expr = std::variant<Grouping, Binary, Unary, Literal, Variable, Logical>;

struct Grouping

{
    Expr *expr;
};

struct Binary
{
    Expr *left;
    Expr *right;
    TokenType op;
};

struct Unary
{
    Expr *expr;
    TokenType op;
};

// terminal nodes
struct Literal
{
    Value value;
    // this was commented out because Value was changed from
    // optional<variant> to variant
    // Literal(std::variant<std::string, double, bool, std::monostate> rawValue)
    // {
    //     // needed to satisfy the std::optional constructor
    //     value = rawValue;
    // }
};

struct Variable
{
    std::string name;
};

// cant reuse Binary for this, since in some cases
// a logical expression doesnt evaluate fully
// if one part already evaluates true
struct Logical
{
    Expr *left;
    Expr *right;
    TokenType op;
};