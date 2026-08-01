#pragma once

#include <unordered_map>
#include <string>

#include "Token.hpp"

class Environment
{
public:
    // allow redefinition/redeclaration of a variable
    void define(const Token &token, const Value &value);

    void assign(const std::string &name, const Value &value);

    const Value get(const std::string &name);

private:
    std::unordered_map<std::string, Value> varToValue_;
};