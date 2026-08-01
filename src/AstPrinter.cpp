
#include "AstPrinter.hpp"

AstPrinter::AstPrinter()
{
}

void AstPrinter::print(Expr *expr)
{
    std::visit(
        overloaded{
            [this](Grouping &e)
            {
                std::cout << "(group ";
                print(e.expr);
                std::cout << ")";
            },
            [this](Binary &e)
            {
                std::cout << '(';
                print(e.left);
                std::cout << ' ' << Token::tokenTypeToString(e.op) << ' ';
                print(e.right);
                std::cout << ')';
            },
            [this](Unary &e)
            {
                std::cout << '(' << Token::tokenTypeToString(e.op);
                print(e.expr);
                std::cout << ')';
            },
            [this](Literal &e)
            {
                printValueVariant(e.value);
            }},
        *expr);
}

void AstPrinter::printValueVariant(Value &value)
{
    return std::visit(overloaded{[](std::monostate)
                                 { std::cout << "nil"; },
                                 [](bool v)
                                 { std::cout << (v ? "true" : "false"); },
                                 [](auto &&v)
                                 {
                                     std::cout << v;
                                 }},
                      value);
}