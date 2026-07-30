
#include "AstPrinter.hpp"

AstPrinter::AstPrinter()
{
}

std::string AstPrinter::tokenTypeToString(TokenType tokenType)
{
    switch (tokenType)
    {
    case TokenType::LEFT_PAREN:
        return "(";
    case TokenType::RIGHT_PAREN:
        return ")";
    case TokenType::LEFT_BRACE:
        return "{";
    case TokenType::RIGHT_BRACE:
        return "}";
    case TokenType::COMMA:
        return ",";
    case TokenType::DOT:
        return ".";
    case TokenType::MINUS:
        return "-";
    case TokenType::PLUS:
        return "+";
    case TokenType::SEMICOLON:
        return ";";
    case TokenType::SLASH:
        return "/";
    case TokenType::STAR:
        return "*";
    case TokenType::BANG:
        return "!";
    case TokenType::BANG_EQUAL:
        return "!=";
    case TokenType::EQUAL:
        return "=";
    case TokenType::EQUAL_EQUAL:
        return "==";
    case TokenType::GREATER:
        return ">";
    case TokenType::GREATER_EQUAL:
        return ">=";
    case TokenType::LESS:
        return "<";
    case TokenType::LESS_EQUAL:
        return "<=";
    case TokenType::IDENTIFIER:
        return "IDENTIFIER";
    case TokenType::STRING:
        return "STRING";
    case TokenType::NUMBER:
        return "NUMBER";
    case TokenType::AND:
        return "and";
    case TokenType::CLASS:
        return "class";
    case TokenType::ELSE:
        return "else";
    case TokenType::FALSE:
        return "false";
    case TokenType::FUN:
        return "fun";
    case TokenType::FOR:
        return "for";
    case TokenType::IF:
        return "if";
    case TokenType::NIL:
        return "nil";
    case TokenType::OR:
        return "or";
    case TokenType::PRINT:
        return "print";
    case TokenType::RETURN:
        return "return";
    case TokenType::SUPER:
        return "super";
    case TokenType::THIS:
        return "this";
    case TokenType::TRUE:
        return "true";
    case TokenType::VAR:
        return "var";
    case TokenType::WHILE:
        return "while";
    case TokenType::END_OF_FILE:
        return "EOF";
    }
    throw std::logic_error("unhandled TokenType in opToString");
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
                std::cout << ' ' << tokenTypeToString(e.op) << ' ';
                print(e.right);
                std::cout << ')';
            },
            [this](Unary &e)
            {
                std::cout << '(' << tokenTypeToString(e.op);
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