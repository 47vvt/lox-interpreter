#pragma once

#include <optional>
#include <string>
#include <variant>

#include "TokenType.hpp"

// prev solution:
// even tho this prevents illegal states, it requires
// some enum hierarchy for token type and is bad taste

// using Token = std::variant<NonLiteral, Literal>;

// struct NonLiteral
// {
//     TokenType tokenType;
//     uint64_t lineNumber;
//     std::string lexeme;
// };

// // literals carry a true value field

// using Value = std::variant<double, std::string, bool, std::monostate>;

// struct Literal
// {
//     TokenType tokenType;
//     uint64_t lineNumber;
//     std::string lexeme;
//     Value value;
// };

// prevent illegal state by restricting the possible constructors

using Value = std::optional<std::variant<std::string, double, bool, std::monostate>>;

struct Token
{
    // since the lexeme can differ for the same token type (i.e. literals)
    // we need to pass it as an arg
    Token(uint64_t lineNumber, TokenType tokenType, std::string lexeme);

    uint64_t lineNumber_;
    TokenType tokenType_;
    std::string lexeme_;
    Value value_;

    void printToken();

    bool hasValue() const;
};
