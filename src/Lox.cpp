

#include "Lox.hpp"

void Lox::runFile(const char *path)
{
    freopen(path, "r", stdin);
    auto file = std::ifstream(path);
    auto ss = std::ostringstream();
    ss << file.rdbuf();
    run(ss.str());
}

// interactive terminal session (like python)
void Lox::runPrompt()
{
    while (true)
    {
        auto line = std::string{};
        std::cout << "> ";
        getline(std::cin, line, '\n');

        if (line.empty())
        {
            break;
        }
        run(line);
    }
}

void Lox::run(const std::string rawProgram)
{
    auto lexer = Lexer();
    auto tokens = lexer.scanTokens(rawProgram);

    // print out the tokens for now
    for (auto &token : tokens)
    {
        std::cout << token << '\n';
    }
}

// entry point
int main(int argc, char *argv[])
{
    if (argc > 2)
    {
        std::cout << "Usage: ./Lox [program]";
    }
    else if (argc == 2)
    {
        Lox::runFile(argv[1]);
    }
    else
    {
        Lox::runPrompt();
    }
}