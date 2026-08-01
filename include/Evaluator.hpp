

/*

to evaluate a node
- evaluate left and right into literals
- given the op, left, right tokentypes, lookup if an operation func exists in a map
- if it does, pass the args to that func. this func should return a literal
- return this literal

an alternative implementation:
i.e. use a binary operator for example
- do a linear pass over all the binary operators
- use some predicate to detect whether the args are valid for that operator
- i.e. one arg is a number, other is a string, op is a *, then maybe it becomes a repeater
- might simplify error handling?
    - if operator with valid args is not contained in the vector, say invalid params for op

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
    Evaluator();

    Value evaluate(Expr *root);

private:
    Value evaluateBinaryNode(Binary &node);
    Value evaluateUnaryNode(Unary &node);

    // const Value& is used as a param so the lambda can bind to both l and r values
    // i.e. left = evaluate(..); binaryHandler(left, ..)
    // or binaryHandler(evaluate(..), ..)

    std::unordered_map<TokenType, std::function<Value(const Value &, const Value &)>> binaryHandler;
    std::unordered_map<TokenType, std::function<Value(const Value &)>> unaryHandler;
};
