#include <iostream>
#include <stdexcept>
#include <unordered_set>

#include "postfix_form_simple.h"
#include "stack.h"

int ArithmeticExpression::getPriority(char op) {
	switch (op) {
		case '*': return 3; break;
		case '/': return 3; break;
		case '+': return 2; break;
		case '-': return 2; break;
		case '(': return 1; break;
		default: throw std::invalid_argument("The operation has not been transferred!");
	}
}

bool ArithmeticExpression::isVariable(char c) noexcept {
	return c >= 'A' && c <= 'Z' || c >= 'a' && c <= 'z';
}

bool ArithmeticExpression::isBinaryOperation(char c) noexcept {
	return c == '+' || c == '-' || c == '*' || c == '/';
}

ArithmeticExpression::ArithmeticExpression(const std::string& expr) {
	if (expr.length() == 0) {
		throw std::invalid_argument("An empty expression was passed!");
	}
	if (expr[0] != '(' && !isVariable(expr[0])) {
		throw std::invalid_argument("The expression starts with an invalid character!");
	}
	if (expr[expr.length() - 1] != ')' && !isVariable(expr[expr.length() - 1])) {
		throw std::invalid_argument("The expression ends with an invalid character!");
	}
	int countOpeningBracket{}, countClosingBracket{};
	if (expr[0] == '(') countOpeningBracket++;
	for (size_t i = 1; i < expr.length(); i++) {
		if (expr[i] == '(') {
			countOpeningBracket++;
			if (isVariable(expr[i - 1]) || expr[i - 1] == ')') {
				throw std::invalid_argument("The expression contains missing operator before opening parenthesis!");
			}
		}
		else if (expr[i] == ')') {
			countClosingBracket++;
			if (countClosingBracket > countOpeningBracket) {
				throw std::invalid_argument("The expression contains unbalanced parentheses!");
			}
			if (isBinaryOperation(expr[i - 1])) {
				throw std::invalid_argument("The expression contains a closing parenthesis after the operation!");
			}
			if (expr[i - 1] == '(') {
				throw std::invalid_argument("The expression contains empty parentheses!");
			}
		}
		else if (isBinaryOperation(expr[i])) {
			if (expr[i - 1] == '(') {
				throw std::invalid_argument("The expression contains an operation after the opening parenthesis!");
			}
			if (isBinaryOperation(expr[i - 1])) {
				throw std::invalid_argument("The expression contains two operators in a row!");
			}
		}
		else if (isVariable(expr[i])) {
			if (isVariable(expr[i - 1]) || expr[i - 1] == ')') {
				throw std::invalid_argument("The expression contains missing operator between operands!");
			}
		}
		else {
			throw std::invalid_argument("The expression contains an invalid character!");
		}
	}
	if (countOpeningBracket != countClosingBracket) {
		throw std::invalid_argument("The expression contains unbalanced parentheses!");
	}

	Stack<char> stackValues(static_cast<int>(expr.length()));
	Stack<char> stackOperations(static_cast<int>(expr.length()));
	for (char c : expr) {
		if (isVariable(c)) {
			stackValues.push(c);
		}
		else if (c == '(') {
			stackOperations.push(c);
		}
		else if (c == ')') {
			while (stackOperations.top() != '(') {
				stackValues.push(stackOperations.top());
				stackOperations.pop();
			}
			stackOperations.pop();
		}
		else {
			while (!stackOperations.isEmpty() && getPriority(stackOperations.top()) >= getPriority(c)) {
				stackValues.push(stackOperations.top());
				stackOperations.pop();
			}
			stackOperations.push(c);
		}
	}
	while (!stackOperations.isEmpty()) {
		stackValues.push(stackOperations.top());
		stackOperations.pop();
	}

	expression = expr;
	postfixForm.reserve(stackValues.size());
	while (!stackValues.isEmpty()) {
		postfixForm += stackValues.top();
		stackValues.pop();
	}
	std::reverse(postfixForm.begin(), postfixForm.end());
}

std::string ArithmeticExpression::getExpression() const {
	return expression;
}
std::string ArithmeticExpression::getPostfixForm() const {
	return postfixForm;
}

std::vector<char> ArithmeticExpression::getVariables() const {
	std::unordered_set<char> uniqueVariables;
	std::vector<char> result;

	for (char c : postfixForm) {
		if (isVariable(c) && uniqueVariables.insert(c).second) {
			result.push_back(c);
		}
	}

	return result;
}

double ArithmeticExpression::compute(const std::vector<std::pair<char, double>>& listOfValues) const {

}