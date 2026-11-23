#include <iostream>
#include <stdexcept>

#include "postfix_form_simple.h"
#include "stack.h"

int ArithmeticExpression::getPriority(char op) {
	switch (op) {
		case '*': return 3; break;
		case '/': return 3; break;
		case '+': return 2; break;
		case '-': return 2; break;
		case '(': return 1; break;
		default: return -1;
	}
}