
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
                this->print(e.expr);
                std::cout << ")";
            },
            [this](Binary &e)
            {
                std::cout << '(';
                this->print(e.left);
                std::cout << ' ' << static_cast<char>(e.op) << ' ';
                this->print(e.right);
                std::cout << ')';
            },
            [this](Unary &e)
            {
                std::cout << '(' << static_cast<char>(e.op);
                this->print(e.expr);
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
    if (value == std::nullopt)
    {
        throw std::logic_error("found literal with no legal value");
    }
    return std::visit(overloaded{[](std::monostate)
                                 { std::cout << "nil"; },
                                 [](auto &&v)
                                 { std::cout << v; }},
                      *value);
}