

/*

to evaluate a node
- evaluate left and right into literals
- given the op, left, right tokentypes, lookup if an operation func exists in a map
- if it does, pass the args to that func. this func should return a literal
- return this literal


*/
#pragma once

#include <unordered_map>
#include <array>
#include <functional>
#include <variant>

#include "Utils.hpp"
#include "TokenType.hpp"
#include "Expr.hpp"

class Evaluator
{
public:
    Evaluator() {

    };

    Value evaluate(Expr *root)
    {

        return std::visit(overloaded{[this](Grouping &node)
                                     { return evaluate(node.expr); },
                                     [this](Binary &node)
                                     {
                                         return evaluateBinaryNode(node);
                                     },
                                     [this](Unary &node)
                                     {
                                         return evaluateUnaryNode(node);
                                     },
                                     [](Literal &node)
                                     {
                                         return node.value;
                                     }},
                          *root);
    }

private:
    Value evaluateBinaryNode(Binary &node)
    {
        auto left = evaluate(node.left);
        auto right = evaluate(node.right);

        return binaryHandler[node.op](left, right);
    }

    Value evaluateUnaryNode(Unary &node)
    {
        return unaryHandler[node.op](evaluate(node.expr));
    }

    // const Value& is used as a param so the lambda can bind to both l and r values
    // i.e. left = evaluate(..); binaryHandler(left, ..)
    // or binaryHandler(evaluate(..), ..)

    std::unordered_map<TokenType, std::function<Value(const Value &, const Value &)>> binaryHandler = {
        {TokenType::MINUS, [](const Value &l, const Value &r)
         { return std::get<double>(l) - std::get<double>(r); }},
        {TokenType::PLUS, [](const Value &l, const Value &r)
         { return std::get<double>(l) + std::get<double>(r); }},
        {TokenType::SLASH, [](const Value &l, const Value &r)
         { return std::get<double>(l) / std::get<double>(r); }},
        {TokenType::STAR, [](const Value &l, const Value &r)
         { return std::get<double>(l) * std::get<double>(r); }},
        {TokenType::GREATER, [](const Value &l, const Value &r)
         { return std::get<double>(l) > std::get<double>(r); }},
        {TokenType::GREATER_EQUAL, [](const Value &l, const Value &r)
         { return std::get<double>(l) >= std::get<double>(r); }},
        {TokenType::LESS, [](const Value &l, const Value &r)
         { return std::get<double>(l) < std::get<double>(r); }},
        {TokenType::LESS_EQUAL, [](const Value &l, const Value &r)
         { return std::get<double>(l) <= std::get<double>(r); }},
        {TokenType::EQUAL_EQUAL, [](const Value &l, const Value &r)
         { return l == r; }},
        {TokenType::BANG_EQUAL, [](const Value &l, const Value &r)
         { return l != r; }},
    };

    std::unordered_map<TokenType, std::function<Value(const Value &)>> unaryHandler = {
        {TokenType::MINUS, [](const Value &v)
         { return -std::get<double>(v); }},
        {TokenType::BANG, [](const Value &v)
         { return std::holds_alternative<std::monostate>(v) or v == Value{false}; }}};
};