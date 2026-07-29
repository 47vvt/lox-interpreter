
#include "Lexer.hpp"

// builds a DFA for recognising tokens by pattern matching
// endings self loop to themselves
// alpha -> alphanumeric (guaranteed identifier)
// alpha -> alpha (check if its a keyword post traverse)
// numeric -> dot -> numeric

std::unordered_map<std::string, TokenType> Lexer::keywords_ = {
    {"and", TokenType::AND},
    {"class", TokenType::CLASS},
    {"else", TokenType::ELSE},
    {"false", TokenType::FALSE},
    {"for", TokenType::FOR},
    {"fun", TokenType::FUN},
    {"if", TokenType::IF},
    {"nil", TokenType::NIL},
    {"or", TokenType::OR},
    {"print", TokenType::PRINT},
    {"return", TokenType::RETURN},
    {"super", TokenType::SUPER},
    {"this", TokenType::THIS},
    {"true", TokenType::TRUE},
    {"var", TokenType::VAR},
    {"while", TokenType::WHILE},
};

Lexer::Lexer(const std::string rawProgram)
    : rawProgram_(rawProgram),
      start_(std::begin(rawProgram_)), it_(std::begin(rawProgram_)), lineNumber_(0)
{
    constructSpecialTrie();
}

void Lexer::constructSpecialTrie()
{
    auto specialTokens = std::vector<std::pair<std::string, TokenType>>{
        {"(", TokenType::LEFT_PAREN},
        {")", TokenType::RIGHT_PAREN},
        {"{", TokenType::LEFT_BRACE},
        {"}", TokenType::RIGHT_BRACE},
        {",", TokenType::COMMA},
        {".", TokenType::DOT},
        {"-", TokenType::MINUS},
        {"+", TokenType::PLUS},
        {";", TokenType::SEMICOLON},
        {"/", TokenType::SLASH},
        {"*", TokenType::STAR},
        {"!", TokenType::BANG},
        {"!=", TokenType::BANG_EQUAL},
        {"=", TokenType::EQUAL},
        {"==", TokenType::EQUAL_EQUAL},
        {">", TokenType::GREATER},
        {">=", TokenType::GREATER_EQUAL},
        {"<", TokenType::LESS},
        {"<=", TokenType::LESS_EQUAL},
    };

    root_ = new Node('\0');

    for (auto &[lexeme, tokenType] : specialTokens)
    {
        // TODO: insert entry (lexeme, tokenType) into the trie rooted at root
        insertToTrie(lexeme, tokenType);
    }
}

std::vector<Token> Lexer::scanTokens()
{

    while (not isAtEnd())
    {
        auto curChar = peek();
        if (curChar == ' ')
        {
            consume();
            start_ = it_;
            continue;
        }

        if (std::isdigit(curChar))
        {
            number();
        }
        else if (std::isalpha(curChar))
        {
            // could be keyword or identifier
            alpha();
        }
        else if (curChar == '"')
        {
            string();
        }
        else if (curChar == '\n')
        {
            lineNumber_++;
        }
        else
        {
            special();
        }
    }
    return tokensToOutput_;
}

void Lexer::number()
{
    enum class State
    {
        Start,
        Dot,
        WholeNumber,
        FractionalNumber,
        End
    };
    auto state = State::Start;

    while (state != State::End)
    {
        auto curChar = peek();
        switch (state)
        {
        case State::Start:
            if (std::isdigit(curChar))
            {
                state = State::WholeNumber;
                consume();
            }
            else
            {
                throw std::logic_error("not a valid number");
            }
            break;
        case State::Dot:
            if (std::isdigit(curChar))
            {
                state = State::FractionalNumber;
                consume();
            }
            else
            {
                throw std::logic_error("not a valid number");
            }
            break;
        case State::WholeNumber:
            if (curChar == '.')
            {
                state = State::Dot;
                consume();
            }
            else if (std::isdigit(curChar))
            {
                consume();
            }
            else
            {
                state = State::End;
            }
            break;
        case State::FractionalNumber:
            if (not std::isdigit(curChar))
            {
                state = State::End;
            }
            else
            {
                consume();
            }
            break;
        }
    }
    auto lexeme = std::string(start_, it_);
    start_ = it_;
    auto token = Token(lineNumber_, TokenType::NUMBER, lexeme);
    tokensToOutput_.push_back(token);
}

void Lexer::alpha()
{
    enum class State
    {
        Start,
        AlphaNumChar,
        End
    };
    auto state = State::Start;

    while (state != State::End)
    {
        auto curChar = peek();
        switch (state)
        {
        case State::Start:
            if (std::isalnum(curChar))
            {
                state = State::AlphaNumChar;
                consume();
            }
            else
            {
                throw std::logic_error("not a valid identifier");
            }
            break;
        case State::AlphaNumChar:
            if (std::isalnum(curChar))
            {
                consume();
            }
            else
            {
                state = State::End;
            }
            break;
        }
    }
    auto lexeme = std::string(start_, it_);
    start_ = it_;

    auto keywordsIt = keywords_.find(lexeme);
    TokenType tokenType;
    if (keywordsIt != std::end(keywords_))
    {
        tokenType = keywordsIt->second;
    }
    else
    {
        tokenType = TokenType::IDENTIFIER;
    }
    auto token = Token(lineNumber_, tokenType, lexeme);
    tokensToOutput_.push_back(token);
}

void Lexer::string()
{
    enum class State
    {
        Start,
        Body,
        End
    };
    auto state = State::Start;

    assert(peek() == '"');
    consume();

    while (state != State::End)
    {
        auto curChar = peek();
        switch (state)
        {
        case State::Start:
            if (curChar == '"')
            {
                state = State::End;
            }
            else
            {
                state = State::Body;
            }
            consume();
            break;
        case State::Body:
            if (curChar == '"')
            {
                state = State::End;
            }
            consume();
            break;
        }
    }
    auto lexeme = std::string(start_ + 1, it_ - 1);
    start_ = it_;
    auto token = Token(lineNumber_, TokenType::STRING, lexeme);
    tokensToOutput_.push_back(token);
}

void Lexer::insertToTrie(std::string lexeme, TokenType tokenType)
{
    auto curNode = root_;
    auto lexemeIdx = 0u;
    while (lexemeIdx < lexeme.size())
    {
        auto curChar = lexeme[lexemeIdx];
        // couldnt find neighbour; create new branch/node
        if (curNode->next.find(curChar) == std::end(curNode->next))
        {
            curNode->next.insert({curChar, new Node(curChar)});
        }
        curNode = curNode->next[curChar];
        lexemeIdx++;
    }
    curNode->tokenType = tokenType;
}

// traverse the trie to find an ending corresponding to a valid token type
void Lexer::special()
{
    auto curNode = root_;

    while (not isAtEnd())
    {
        auto curChar = peek();
        auto it = curNode->next.find(curChar);
        if (it == std::end(curNode->next))
        {
            if (curNode->isValidTokenType())
            {
                break;
            }
            throw std::logic_error("not a valid special token");
        }
        curNode = it->second;
        consume();
    }

    if (curNode->isValidTokenType())
    {
        auto lexeme = std::string(start_, it_);
        start_ = it_;
        auto newToken = Token(lineNumber_, *(curNode->tokenType), lexeme);
        tokensToOutput_.push_back(newToken);
    }
    else
    {
        throw std::logic_error("not a valid special token");
    }

    // ! we cant extract the full lexeme first since we dont know
    // where it ends !

    // auto isPartOfLexeme = [](char c) -> bool
    // {
    //     return c != ' ' and c != '\0' and c != EOF;
    // };

    // auto lexeme = std::string{};
    // while (isPartOfLexeme(peek()))
    // {
    //     lexeme += consume();
    // }

    // auto lexemeIdx = 0u;
    // while (lexemeIdx < lexeme.size())
    // {
    //     auto curChar = lexeme[lexemeIdx];
    //     auto it = curNode->next.find(curChar);

    //     // not a valid token
    //     if (it == std::end(curNode->next))
    //     {
    //         throw std::logic_error("not a valid special token");
    //     }

    //     curNode = it->second;
    //     lexemeIdx++;
    // }

    // if (curNode->isValidTokenType())
    // {
    //     auto newToken = Token(lineNumber_, *(curNode->tokenType), lexeme);
    //     tokensToOutput_.push_back(newToken);
    // }
    // else
    // {
    //     throw std::logic_error("not a valid special token");
    // }
}