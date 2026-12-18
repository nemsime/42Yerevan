#include "RPN.hpp"
#include <climits>
#include <list>
#include <sstream>
#include <stack>
#include <stdexcept>

RPN::RPN() {
}

RPN::RPN(const RPN&) {
}

RPN& RPN::operator=(const RPN&) {
    return *this;
}

RPN::~RPN() {
}

static bool multiplicationOverflows(int left, int right) {
    if (left > 0)
        return right > INT_MAX / left || right < INT_MIN / left;
    if (left < 0 && right > 0)
        return left < INT_MIN / right;
    return left < 0 && right < 0 && left < INT_MAX / right;
}

static int applyOperator(char operation, int left, int right) {
    switch (operation) {
        case '+':
            if ((right > 0 && left > INT_MAX - right)
                || (right < 0 && left < INT_MIN - right))
                throw std::overflow_error("Addition overflow");
            return left + right;
        case '-':
            if ((right > 0 && left < INT_MIN + right)
                || (right < 0 && left > INT_MAX + right))
                throw std::overflow_error("Subtraction overflow");
            return left - right;
        case '*':
            if (multiplicationOverflows(left, right))
                throw std::overflow_error("Multiplication overflow");
            return left * right;
        case '/':
            if (right == 0)
                throw std::domain_error("Division by zero");
            if (left == INT_MIN && right == -1)
                throw std::overflow_error("Division overflow");
            return left / right;
        default:
            throw std::invalid_argument("Invalid operator");
    }
}

int RPN::evaluate(const std::string& expression) const {
    std::stack<int, std::list<int> > operands;
    std::istringstream input(expression);
    std::string token;

    while (input >> token) {
        if (token.size() != 1)
            throw std::invalid_argument("Expected a single digit or operator");

        const char symbol = token[0];
        if (symbol >= '0' && symbol <= '9') {
            operands.push(symbol - '0');
        } else {
            if (operands.size() < 2)
                throw std::invalid_argument("Missing operands");
            const int right = operands.top();
            operands.pop();
            const int left = operands.top();
            operands.pop();
            operands.push(applyOperator(symbol, left, right));
        }
    }

    if (operands.size() != 1)
        throw std::invalid_argument("Expected a single result");
    return operands.top();
}
