
#pragma once

#include <fstream>
#include <iostream>
#include <sstream>

#include "Lexer.hpp"
#include "TokenType.hpp"
#include "AstPrinter.hpp"
#include "Expr.hpp"
#include "Parser.hpp"
#include "Evaluator.hpp"

class Lox
{
public:
    static bool hadError_;

    void runFile(const char *path);
    // interactive terminal session (like python)
    void runPrompt();

    static void error(uint64_t lineNumber, const std::string msg);

private:
    void run(const std::string rawProgram);

    static void report(uint64_t lineNumber, const std::string where, const std::string msg);
};