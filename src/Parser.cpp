
#include "Parser.hpp"

Parser::Parser(std::vector<Token> &tokens)
    : tokens_(std::move(tokens)), it_(std::begin(tokens_))
{
}

std::vector<Stmt *> Parser::parse()
{
    return program();
}

std::vector<Stmt *> Parser::program()
{
    auto statements = std::vector<Stmt *>();

    while (not isAtEnd())
    {
        statements.push_back(block());
    }
    return statements;
}

Stmt *Parser::block()
{
    // treat each block as a statement
    if (not match({TokenType::LEFT_BRACE}))
    {
        return declaration();
    }
    consume();
    auto statements = std::vector<Stmt *>();

    while (not isAtEnd())
    {
        if (match({TokenType::RIGHT_BRACE}))
        {
            consume();
            return new Stmt(Block{std::move(statements)});
        }
        statements.push_back(block());
    }
    throw std::logic_error("right brace was not found for left brace; block wasnt closed");
}

Stmt *Parser::declaration()
{
    if (match({TokenType::VAR}))
    {
        return variableDeclaration();
    }

    return statement();
}

Stmt *Parser::statement()
{
    static const auto dispatch = std::unordered_map<TokenType, Stmt *(Parser::*)()>{
        {TokenType::PRINT, &Parser::printStmt},
        {TokenType::IF, &Parser::ifStmt},
        {TokenType::WHILE, &Parser::whileStmt},
        {TokenType::FOR, &Parser::forStmt},
    };

    const auto found = dispatch.find(peek().tokenType_);
    if (found == std::end(dispatch))
    {
        return exprStmt();
    }

    return (this->*found->second)();
}

Stmt *Parser::printStmt()
{
    consume();
    auto newNode = new Stmt(Print{expression()});
    match({TokenType::SEMICOLON}, "expression statement doesnt end in semicolon");

    consume();
    return newNode;
}

Stmt *Parser::ifStmt()
{
    consume();
    match({TokenType::LEFT_PAREN}, "if statement requires opening parentheses around condition");
    consume();

    auto condition = expression();

    match({TokenType::RIGHT_PAREN}, "if statement requires closing parentheses around condition");
    consume();

    auto body = block();

    auto newNode = new Stmt(If{condition, body});
    return newNode;
}

Stmt *Parser::whileStmt()
{
    consume();
    match({TokenType::LEFT_PAREN}, "while statement requires opening parentheses around condition");
    consume();

    auto condition = expression();

    match({TokenType::RIGHT_PAREN}, "while statement requires closing parentheses around condition");
    consume();

    auto body = block();

    auto newNode = new Stmt(While{condition, body});
    return newNode;
}

// syntactic sugar for a while statement
Stmt *Parser::forStmt()
{
    consume();
    match({TokenType::LEFT_PAREN}, "while statement requires opening parentheses around condition");
    consume();

    // (initialiser; condition; update stmt)

    Stmt *initialiser = nullptr;
    if (match({TokenType::VAR}))
    {
        initialiser = variableDeclaration();
    }
    else
    {
        initialiser = exprStmt();
    }

    Expr *condition = expression();
    match({TokenType::SEMICOLON}, "for loop condition must end in a semicolon");
    consume();

    Expr *increment = expression();
    match({TokenType::RIGHT_PAREN}, "for loop condition must end in semicolon");
    consume();

    auto ogBody = block();
    auto endStmt = new Stmt(Expr{*increment});
    auto newWhileBodyStatements = std::vector<Stmt *>{ogBody, endStmt};
    auto whileBodyWrapper = new Stmt(Block{std::move(newWhileBodyStatements)});

    auto whileNode = new Stmt(While{condition, whileBodyWrapper});

    // need to include the initialiser
    auto newOuterStatements = std::vector<Stmt *>{initialiser, whileNode};
    auto outerWrapper = new Stmt(Block{std::move(newOuterStatements)});

    return outerWrapper;
}

Stmt *Parser::exprStmt()
{
    auto newNode = new Stmt(*expression());
    if (not match({TokenType::SEMICOLON}))
    {
        throw std::logic_error("expression statement doesnt end in semicolon");
    }

    consume();
    return newNode;
}

Stmt *Parser::variableDeclaration()
{
    consume();
    if (not match({TokenType::IDENTIFIER}))
    {
        throw std::logic_error("not a valid identifier to assign to");
    }

    // the token of the identifier
    auto identifier = consume();

    if (not match({TokenType::EQUAL}))
    {
        if (match({TokenType::SEMICOLON}))
        {
            // initialise the variable to null
            // need to create a new dummy nil expr node for this
            consume();
            auto expr = new Expr(Literal{std::monostate{}});
            return new Stmt(Var{identifier, expr});
        }
        throw std::logic_error("invalid variable declaration");
    }
    consume();
    auto newNode = new Stmt(Var{identifier, expression()});
    if (not match({TokenType::SEMICOLON}))
    {
        throw std::logic_error("missing semicolon in variable declaration");
    }
    consume();
    return newNode;
}

Expr *Parser::expression()
{
    return assignment();
}

Expr *Parser::assignment()
{
    auto curNode = operatorOr();
    if (match({TokenType::EQUAL}))
    {
        if (not std::holds_alternative<Variable>(*curNode))
        {
            throw std::logic_error("failed to assign - variable is not an l-value");
        }
        consume();
        return new Expr(Binary{curNode, assignment(), TokenType::EQUAL});
    }
    return curNode;
}

Expr *Parser::operatorOr()
{
    auto curNode = operatorAnd();
    while (match({TokenType::OR}))
    {
        consume();
        curNode = new Expr(Logical{curNode, operatorOr(), TokenType::OR});
    }
    return curNode;
}

Expr *Parser::operatorAnd()
{
    auto curNode = equality();
    while (match({TokenType::AND}))
    {
        consume();
        curNode = new Expr(Logical{curNode, operatorAnd(), TokenType::AND});
    }
    return curNode;
}

Expr *Parser::equality()
{
    auto curNode = comparison();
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
    if (match({TokenType::STRING, TokenType::NUMBER, TokenType::FALSE, TokenType::TRUE}))
    {
        return new Expr(Literal{consume().value_.value()});
    }
    if (match({TokenType::IDENTIFIER}))
    {
        return new Expr(Variable{consume().lexeme_});
    }
    throw std::logic_error("primary() tried to parse a non-literal");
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

bool Parser::match(std::initializer_list<TokenType> tokenTypes, const std::string &errMsg)
{
    if (not match(tokenTypes))
    {
        throw std::logic_error(errMsg);
    }
    return true;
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
