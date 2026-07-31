
#include "Parser.hpp"

Parser::Parser(std::vector<Token> &tokens)
    : tokens_(std::move(tokens)), it_(std::begin(tokens_))
{
}

Expr *Parser::equality()
{
    auto curNode = comparison();
    // while (match({TokenType::EQUAL_EQUAL, TokenType::BANG_EQUAL}))
    // {
    //     auto op = peek().tokenType_;
    //     consume();
    //     auto right = comparison();
    //     curNode = new Expr(Binary{curNode, right, op});
    // }
    if (match({TokenType::EQUAL_EQUAL, TokenType::BANG_EQUAL}))
    {
        auto op = peek().tokenType_;
        consume();
        return new Expr(Binary{curNode, equality(), op});
    }
    return curNode;
}

Expr *Parser::comparison()
{
    auto curNode = term();
    // while (match({TokenType::GREATER_EQUAL,
    //               TokenType::LESS_EQUAL,
    //               TokenType::GREATER,
    //               TokenType::LESS}))
    // {
    //     auto op = peek().tokenType_;
    //     consume();
    //     auto right = term();
    //     curNode = new Expr(Binary{curNode, right, op});
    // }

    if (match({TokenType::GREATER_EQUAL,
               TokenType::LESS_EQUAL,
               TokenType::GREATER,
               TokenType::LESS}))
    {
        auto op = peek().tokenType_;
        consume();
        return new Expr(Binary{curNode, comparison(), op});
    }
    return curNode;
}

Expr *Parser::term()
{
    auto curNode = factor();
    while (match({TokenType::PLUS,
                  TokenType::MINUS}))
    {
        auto op = peek().tokenType_;
        consume();
        auto right = factor();
        curNode = new Expr(Binary{curNode, right, op});
    }
    return curNode;
}

Expr *Parser::factor()
{
    auto curNode = unary();
    while (match({TokenType::STAR,
                  TokenType::SLASH}))
    {
        auto op = peek().tokenType_;
        consume();
        auto right = unary();
        curNode = new Expr(Binary{curNode, right, op});
    }
    return curNode;
}

Expr *Parser::unary()
{
    if (match({TokenType::BANG,
               TokenType::MINUS}))
    {
        auto op = peek().tokenType_;
        consume();
        return new Expr(Unary{unary(), op});
    }

    return primary();
}

Expr *Parser::primary()
{
    if (match({TokenType::LEFT_PAREN}))
    {
        consume();
        auto expr = expression();
        if (consume().tokenType_ != TokenType::RIGHT_PAREN)
        {
            throw std::logic_error("expected right parentheses");
        }
        return expr;
    }
    if (not peek().hasValue())
    {
        throw std::logic_error("primary() tried to parse a non-literal");
    }
    auto newNode = new Expr(Literal(peek().value_.value()));
    consume();
    return newNode;
}

Expr *Parser::expression()
{
    return equality();
}

Expr *Parser::parse()
{
    // while (not isAtEnd())
    // {
    // auto& curToken = peek();

    // switch (curToken.tokenType) {
    //     case TokenType::STRING:
    //         primary();
    //         break;
    //     case TokenType::
    // }
    /*
    precedence hierarchy of evaluation
    - equality
    - comparison
    - term
    - factor
    - unary
    - primary (literals and parentheses)

    */

    return expression();
    // }
}

bool Parser::match(std::initializer_list<TokenType> tokenTypes)
{
    if (isAtEnd())
    {
        return false;
    }
    return std::any_of(std::begin(tokenTypes), std::end(tokenTypes),
                       [this](auto &tokenType) -> bool
                       {
                           return tokenType == peek().tokenType_;
                       });
}

bool Parser::isAtEnd()
{
    return it_ == std::end(tokens_);
}

const Token &Parser::peek()
{
    if (it_ == std::end(tokens_))
    {
        throw std::logic_error("peek() was called when tokens was exhausted");
    }
    return *it_;
}

const Token &Parser::consume()
{
    if (it_ == std::end(tokens_))
    {
        throw std::logic_error("peek() was called when tokens was exhausted");
    }
    return *(it_++);
}

const Token &Parser::previous()
{
    if (it_ == std::begin(tokens_))
    {
        throw std::logic_error("previous() was called when current was at the first token ");
    }
    return *std::prev(it_);
}
