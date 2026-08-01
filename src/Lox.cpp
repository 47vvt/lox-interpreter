#include "Lox.hpp"

bool Lox::hadError_ = false;

void Lox::runFile(const char *path)
{
    auto file = std::ifstream(path);
    auto ss = std::ostringstream();
    ss << file.rdbuf();
    run(ss.str());
    if (hadError_)
    {
        exit(1);
    }
}

// interactive terminal session (like python)
void Lox::runPrompt()
{
    while (true)
    {
        auto line = std::string{};
        std::cout << "> ";
        std::getline(std::cin, line, '\n');

        if (line.empty())
        {
            break;
        }
        run(line);
        hadError_ = false;
    }
}

void Lox::run(const std::string rawProgram)
{
    auto lexer = Lexer(rawProgram);
    auto tokens = lexer.scanTokens();
    for (auto token : tokens)
    {
        token.printToken();
    }

    auto parser = Parser(tokens);
    auto root = parser.parse();

    // auto evaluator = Evaluator{};

    // auto printer = AstPrinter{};
    // printer.print(root);

    // auto finalValue = evaluator.evaluate(root);
    // std::cout << "\nfinal value: ";
    // printer.printValueVariant(finalValue);
    // std::cout << " \n";
}

static void error(uint64_t lineNumber, const std::string msg)
{
}

static void report(uint64_t lineNumber, const std::string where, const std::string msg)
{
}

// entry point
int main(int argc, char *argv[])
{
    auto interpreter = Lox();
    if (argc > 2)
    {
        std::cout << "Usage: ./Lox [program]";
    }
    else if (argc == 2)
    {
        interpreter.runFile(argv[1]);
    }
    else
    {
        interpreter.runPrompt();
    }
}