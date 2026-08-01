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
        break;
    default:
        value_ = std::nullopt;
        break;
    }
}
#include "AstPrinter.hpp"

void Token::printToken()
{
    auto printer = AstPrinter{};
    std::cout << lineNumber_ << ' ' << lexeme_ << ' ' << printer.tokenTypeToString(tokenType_) << '\n';
}

bool Token::hasValue() const
{
    return value_ != std::nullopt;
}