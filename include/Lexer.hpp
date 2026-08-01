#pragma once

#include <vector>
#include <string>
#include <sstream>
#include <iterator>
#include <cctype>
#include <iostream>
#include <cassert>
#include <optional>
#include <unordered_map>
#include <utility>

#include "TokenType.hpp"
#include "Token.hpp"

class Lexer
{
public:
    std::vector<Token> scanTokens();

    Lexer(const std::string rawProgram);

private:
    const std::string rawProgram_;
    std::string::const_iterator start_, it_;
    uint64_t lineNumber_;

    static std::unordered_map<std::string, TokenType> keywords_;

    struct Node
    {
        char specialChar;
        std::optional<TokenType> tokenType;
        std::unordered_map<char, Node *> next;

        bool isValidTokenType()
        {
            return tokenType != std::nullopt;
        }

        // Node(char specialChar, TokenType tokenType)
        //     : specialChar(specialChar), tokenType(tokenType)
        // {
        // }

        Node(char specialChar)
            : specialChar(specialChar), tokenType(std::nullopt)
        {
        }

        ~Node()
        {
            for (auto [c, neighbour] : next)
            {
                delete neighbour;
            }
        }
    };

    Node *root_;

    std::vector<Token> tokensToOutput_;

    void insertToTrie(std::string lexeme, TokenType tokenType);

    void constructSpecialTrie();

    char consume()
    {
        if (it_ == std::end(rawProgram_))
        {
            return '\0';
        }
        return *(it_++);
    }

    void skipChar()
    {
        ++it_;
        ++start_;
    }

    char peek()
    {
        if (it_ == std::end(rawProgram_))
        {
            return '\0';
        }
        return *it_;
    }

    bool isAtEnd()
    {
        return it_ == std::end(rawProgram_);
    }

    // subscanners

    // DFA with self loops using switch case instead of nodes
    // since the tree is built before runtime (no need to extend dynamically)
    void number();

    void alpha();

    void string();

    // trie-like pattern matching to make special char sequences extensible
    // excludes " since that is reserved for recognising string patterns
    void special();
};