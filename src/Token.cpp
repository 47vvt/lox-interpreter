#include "Token.hpp"

Token::Token(uint64_t lineNumber, TokenType tokenType, std::string lexeme)
    : lineNumber_(lineNumber), tokenType_(tokenType), lexeme_(lexeme)
{
    switch (tokenType_)
    {
    case TokenType::NUMBER:
        value_ = std::stod(lexeme_);
        break;
    case TokenType::STRING:
        value_ = lexeme_;
        break;
    case TokenType::TRUE:
        value_ = true;
        break;
    case TokenType::FALSE:
        value_ = false;
        break;
    case TokenType::NIL:
        value_ = std::monostate{};
        break;
    default:
        value_ = std::nullopt;
        break;
    }
}

void Token::printToken()
{
    std::cout << lineNumber_ << ' ' << lexeme_ << ' ' << tokenTypeToString(tokenType_) << '\n';
}

bool Token::hasValue() const
{
    return value_ != std::nullopt;
}

std::string Token::tokenTypeToString(TokenType tokenType)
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