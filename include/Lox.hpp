
#pragma once

#include <fstream>
#include <iostream>
#include <sstream>

#include "Lexer.hpp"

class Lox
{
public:
    static void runFile(const char *path);
    // interactive terminal session (like python)
    static void runPrompt();

private:
    static void run(const std::string rawProgram);
};