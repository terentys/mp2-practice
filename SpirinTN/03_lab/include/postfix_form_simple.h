#ifndef POSTFIX_FORM_SIMPLE_H
#define POSTFIX_FORM_SIMPLE_H

#include <string>
#include <vector>
#include <utility>

class ArithmeticExpression {
private:
    std::string expression;
    std::string postfixForm;

    static bool isVariable(char c) noexcept;
    static bool isBinaryOperation(char c) noexcept;
    static int getPriority(char op);
    static void checkValid(const std::string& expr);
    static std::string buildPostfixForm(const std::string& expr);

public:
    explicit ArithmeticExpression(const std::string& expr);

    std::string getExpression() const;
    std::string getPostfixForm() const;
    std::vector<char> getVariables() const;

    double compute(const std::vector<std::pair<char, double>>& listOfValues) const;
};

#endif