#include "Evaluator.hpp"

Evaluator::Evaluator()
    : binaryHandler{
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
      },
      unaryHandler{
          {TokenType::MINUS, [](const Value &v)
           { return -std::get<double>(v); }},
          {TokenType::BANG, [](const Value &v)
           { return std::holds_alternative<std::monostate>(v) or v == Value{false}; }},
      }
{
}

Value Evaluator::evaluate(Expr *root)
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

Value Evaluator::evaluateBinaryNode(Binary &node)
{
    auto left = evaluate(node.left);
    auto right = evaluate(node.right);

    return binaryHandler[node.op](left, right);
}

Value Evaluator::evaluateUnaryNode(Unary &node)
{
    return unaryHandler[node.op](evaluate(node.expr));
}
