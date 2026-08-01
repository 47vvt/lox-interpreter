#include "Environment.hpp"

void Environment::define(const Token &token, const Value &value)
{
    varToValue_[token.lexeme_] = value;
}

void Environment::assign(const Token &token, const Value &value)
{
    auto it = varToValue_.find(token.lexeme_);
    if (it == std::end(varToValue_))
    {
        throw std::logic_error("assigning to undeclared variable");
    }
    it->second = value;
}

const Value Environment::get(const std::string &name)
{
    auto it = varToValue_.find(name);
    if (it == std::end(varToValue_))
    {
        throw std::logic_error("variable used and referenced before declaration");
    }
    return it->second;
}