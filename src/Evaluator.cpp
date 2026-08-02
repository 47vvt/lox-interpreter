#include "Evaluator.hpp"

Evaluator::Evaluator()
    : binaryHandler_{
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
      unaryHandler_{
          {TokenType::MINUS, [](const Value &v)
           { return -std::get<double>(v); }},
          {TokenType::BANG, [](const Value &v)
           { return std::holds_alternative<std::monostate>(v) or v == Value{false}; }},
      },
      environment_{new Environment()}
{
}

const Value Evaluator::evaluate(Expr *root)
{
    return std::visit(overloaded{[this](Grouping &node)
                                 { return evaluate(node.expr); },
                                 [this](Binary &node)
                                 { return evaluateBinaryNode(node); },
                                 [this](Unary &node)
                                 { return evaluateUnaryNode(node); },
                                 [](Literal &node)
                                 { return node.value; },
                                 [this](Variable &node)
                                 { return environment_->get(node.name); },
                                 [this](Logical &node)
                                 { return evaluateLogicNode(node); }},
                      *root);
}

const Value Evaluator::evaluate(Stmt *root)
{
    return std::visit(overloaded{[this](Var &node)
                                 {
                                     environment_->define(node.name, evaluate(node.valueExpr));
                                     return Value{std::monostate{}};
                                 },
                                 [this](Print &node)
                                 {
                                     AstPrinter::printValueVariant(evaluate(node.expr));
                                     // print statement should return nil
                                     return Value{std::monostate{}};
                                 },
                                 [this](Expr &node)
                                 { return evaluate(&node); },
                                 [this](Block &node)
                                 {
                                     environment_ = Environment::scopeIn(environment_);
                                     for (const auto statement : node.statements)
                                     {
                                         evaluate(statement);
                                     }
                                     environment_ = Environment::scopeOut(environment_);
                                     return Value{std::monostate{}};
                                 },
                                 [this](If &node)
                                 {
                                     if (isTruthy(evaluate(node.condition)))
                                     {
                                         evaluate(node.body);
                                     }
                                     return Value{std::monostate{}};
                                 },
                                 [this](While &node)
                                 {
                                     while (isTruthy(evaluate(node.condition)))
                                     {
                                         evaluate(node.body);
                                     }
                                     return Value{std::monostate{}};
                                 }},
                      *root);
}

// assume the arg being passed is valid
const Value Evaluator::evaluateLogicNode(Logical &node)
{
    auto left = evaluate(node.left);
    if (node.op == TokenType::OR)
    {
        if (isTruthy(left))
        {
            return left;
        }
    }
    else if (node.op == TokenType::AND)
    {
        if (not isTruthy(left))
        {
            return left;
        }
    }
    return evaluate(node.right);
}

const Value Evaluator::evaluateBinaryNode(Binary &node)
{
    // handle assignment as a special case
    if (node.op == TokenType::EQUAL)
    {
        auto &variable = std::get<Variable>(*node.left);
        auto value = evaluate(node.right);
        environment_->assign(variable.name, value);
        return value;
    }

    auto left = evaluate(node.left);
    auto right = evaluate(node.right);

    return binaryHandler_[node.op](left, right);
}

const Value Evaluator::evaluateUnaryNode(Unary &node)
{
    return unaryHandler_[node.op](evaluate(node.expr));
}
