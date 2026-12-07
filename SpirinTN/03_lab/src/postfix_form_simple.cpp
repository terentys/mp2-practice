#include <stdexcept>
#include <algorithm>
#include <array>

#include "postfix_form_simple.h"
#include "stack.h"

constexpr int CHAR_COUNT = 128;

int ArithmeticExpression::getPriority(char op) {
	switch (op) {
		case '*': return 3;
		case '/': return 3;
		case '+': return 2;
		case '-': return 2;
		case '(': return 1;
		default: throw std::invalid_argument("The operation has not been transferred!");
	}
}

bool ArithmeticExpression::isVariable(char c) noexcept {
	return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

bool ArithmeticExpression::isBinaryOperation(char c) noexcept {
	return c == '+' || c == '-' || c == '*' || c == '/';
}

void ArithmeticExpression::checkValid(const std::string& expr) {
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
}

std::string ArithmeticExpression::buildPostfixForm(const std::string& expr) {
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

	std::string postfixForm;
	postfixForm.reserve(expr.length());
	while (!stackValues.isEmpty()) {
		postfixForm += stackValues.top();
		stackValues.pop();
	}
	std::reverse(postfixForm.begin(), postfixForm.end());
	return postfixForm;
}

ArithmeticExpression::ArithmeticExpression(const std::string& expr) {
	checkValid(expr);
	expression = expr;
	postfixForm = buildPostfixForm(expr);
}

std::string ArithmeticExpression::getExpression() const {
	return expression;
}
std::string ArithmeticExpression::getPostfixForm() const {
	return postfixForm;
}

std::vector<char> ArithmeticExpression::getVariables() const {
	std::array<bool, CHAR_COUNT> seen{};
	std::vector<char> result;

	for (char c : postfixForm) {
		if (isVariable(c) && !seen[c]) {
			result.push_back(c);
			seen[c] = true;
		}
	}

	return result;
}

double ArithmeticExpression::compute(const std::vector<std::pair<char, double>>& listOfValues) const {
	std::array<double, CHAR_COUNT> values{};
	std::array<bool, CHAR_COUNT> seen{};

	for (const std::pair<char, double>& p : listOfValues) {
		if (!isVariable(p.first)) {
			throw std::invalid_argument(std::string("Invalid variable name: ") + p.first);
		}
		if (seen[p.first]) {
			throw std::invalid_argument(std::string("Several values for variable: ") + p.first);
		}
		seen[p.first] = true;
		values[p.first] = p.second;
	}

	Stack<double> stackCalculations(static_cast<int>(postfixForm.length()) / 2 + 1);
	for (char c : postfixForm) {
		if (isVariable(c)) {
			if (!seen[c]) {
				throw std::invalid_argument(std::string("Missing value for variable: ") + c);
			}
			stackCalculations.push(values[c]);
		}
		else {
			double op1 = stackCalculations.top();
			stackCalculations.pop();
			double op2 = stackCalculations.top();
			stackCalculations.pop();
			switch (c) {
				case '+': stackCalculations.push(op2 + op1); break;
				case '-': stackCalculations.push(op2 - op1); break;
				case '*': stackCalculations.push(op2 * op1); break;
				case '/': 
					if (op1 == 0.0) {
						throw std::invalid_argument("Division by zero!");
					}
					stackCalculations.push(op2 / op1); 
					break;
			}
		}
	}
	return stackCalculations.top();
}