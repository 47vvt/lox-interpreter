
// THIS IS A STALE FILE; i will update this eventually but its really not used for anything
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
            { printValueVariant(e.value); },
            [this](Variable &e)
            { std::cout << e.name; },
            [this](Logical &e) {}},
        *expr);
}

void AstPrinter::printValueVariant(const Value &value)
{
    std::visit(overloaded{[](std::monostate)
                          { std::cout << "nil"; },
                          [](bool v)
                          { std::cout << (v ? "true" : "false"); },
                          [](auto &&v)
                          { std::cout << v; }},
               value);
    std::cout << '\n';
}