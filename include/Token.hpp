#pragma once

#include <optional>
#include <string>
#include <variant>
#include <iostream>

#include "TokenType.hpp"

using Value = std::variant<std::string, double, bool, std::monostate>;

struct Token
{
    // since the lexeme can differ for the same token type (i.e. literals)
    // we need to pass it as an arg
    Token(uint64_t lineNumber, TokenType tokenType, std::string lexeme);

    uint64_t lineNumber_;
    TokenType tokenType_;
    std::string lexeme_;
    std::optional<Value> value_;

    static std::string tokenTypeToString(TokenType tokenType);

    void printToken();

    bool hasValue() const;
};
