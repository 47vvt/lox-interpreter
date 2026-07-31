#include "Token.hpp"
#include <cassert>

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
    default:
        value_ = std::nullopt;
        break;
    }
}

void Token::printToken()
{
    std::printf("%llu %s\n", lineNumber_, lexeme_.c_str());
}

bool Token::hasValue() const
{
    return value_ != std::nullopt;
}