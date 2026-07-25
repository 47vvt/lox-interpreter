
#include "Lexer.hpp"

std::vector<std::string> Lexer::scanTokens(const std::string rawProgram)
{
    auto ss = std::stringstream(rawProgram);

    auto tokensToOutput = std::vector<std::string>();
    auto token = std::string{};
    while (getline(ss, token, ' '))
    {
        tokensToOutput.push_back(token);
    }

    return tokensToOutput;
}