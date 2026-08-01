
#pragma once

#include <variant>
#include <iostream>
#include <string>

#include "Utils.hpp"
#include "Expr.hpp"
#include "Token.hpp"

class AstPrinter
{
public:
    AstPrinter();

    void print(Expr *expr);

    static void printValueVariant(const Value &value);

private:
};