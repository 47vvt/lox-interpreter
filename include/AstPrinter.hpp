
#pragma once

#include <variant>
#include <iostream>
#include <string>

#include "Utils.hpp"
#include "Expr.hpp"

class AstPrinter
{
public:
    AstPrinter();

    void print(Expr *expr);

    void printValueVariant(Value &value);

    std::string tokenTypeToString(TokenType tokenType);

private:
};