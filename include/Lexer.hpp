#pragma once

#include <vector>
#include <string>
#include <sstream>

class Lexer
{
public:
    std::vector<std::string> scanTokens(const std::string rawProgram);

private:
};