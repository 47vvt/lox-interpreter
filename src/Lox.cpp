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
    // auto lexer = Lexer(rawProgram);
    // auto tokens = lexer.scanTokens();

    // // print out the tokens for now
    // for (auto &token : tokens)
    // {
    //     token.printToken();
    // }

    // auto root = new Expr(Binary{
    //     new Expr(Literal(10.0)),
    //     new Expr(Literal(10.0)),
    //     TokenType::MINUS});

    // Expr *root = Expr{new Binary{
    //     new Unary{
    //         new Literal{123.0},
    //         TokenType::MINUS},
    //     new Grouping{

    // auto root = new Expr(Binary{
    //     new Expr(Unary{
    //         new Expr(Literal(123.0)),
    //         TokenType::MINUS}),

    //     new Expr(Grouping{
    //         new Expr(Literal(10.0))}),

    //     TokenType::STAR});

    auto lexer = Lexer(rawProgram);
    auto tokens = lexer.scanTokens();

    auto parser = Parser(tokens);

    auto root = parser.parse();
    auto printer = AstPrinter{};
    printer.print(root);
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