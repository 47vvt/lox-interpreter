#pragma once

#include <unordered_map>
#include <string>

#include "Token.hpp"

class Environment
{
public:
    Environment(Environment *outerScope);
    Environment();

    // allow redefinition/redeclaration of a variable
    void define(const Token &token, const Value &value);

    void assign(const std::string &name, const Value &value);

    const Value get(const std::string &name);

    static Environment *scopeIn(Environment *outerScope)
    {
        return new Environment(outerScope);
    }

    // frees the inner scope
    static Environment *scopeOut(Environment *innerScope)
    {
        Environment *outerScope = innerScope->outerScope_;
        delete innerScope;
        return outerScope;
    }

private:
    std::unordered_map<std::string, Value> varToValue_;

    Environment *outerScope_;
};