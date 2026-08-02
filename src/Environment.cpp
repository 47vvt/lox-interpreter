#include "Environment.hpp"

Environment::Environment(Environment *outerScope)
    : outerScope_(outerScope)
{
}

Environment::Environment()
    : outerScope_(nullptr)
{
}

void Environment::define(const Token &token, const Value &value)
{
    varToValue_[token.lexeme_] = value;
}

void Environment::assign(const std::string &name, const Value &value)
{

    auto curEnv = this;
    while (curEnv != nullptr)
    {
        auto it = curEnv->varToValue_.find(name);
        if (it != std::end(curEnv->varToValue_))
        {
            it->second = value;
            return;
        }
        curEnv = curEnv->outerScope_;
    }
    throw std::logic_error("assigning to undeclared variable");
}

const Value Environment::get(const std::string &name)
{
    auto curEnv = this;
    while (curEnv != nullptr)
    {
        auto it = curEnv->varToValue_.find(name);
        if (it != std::end(curEnv->varToValue_))
        {
            return it->second;
        }
        curEnv = curEnv->outerScope_;
    }
    throw std::logic_error("variable used and referenced before declaration");
}