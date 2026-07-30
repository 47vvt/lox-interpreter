
#pragma once

#include <variant>
#include <iostream>
#include <string>

#include "Expr.hpp"

template <class... Ts>
struct overloaded : Ts...
{
    using Ts::operator()...;
};
template <class... Ts>
overloaded(Ts...) -> overloaded<Ts...>;

class AstPrinter
{
public:
    AstPrinter();

    void print(Expr *expr);

private:
    void printValueVariant(Value &value);
    std::string tokenTypeToString(TokenType tokenType);
};