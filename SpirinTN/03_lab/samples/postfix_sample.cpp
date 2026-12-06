#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include <utility>
#include <clocale>

#include "postfix_form_simple.h"

int main() {
    setlocale(LC_ALL, "Russian");

    std::string expressionLine;
    std::cout << "Введите арифметическое выражение (без пробелов): ";
    std::getline(std::cin, expressionLine);

    try {
        ArithmeticExpression expression(expressionLine);

        std::cout << "Постфиксная форма: " << expression.getPostfixForm() << std::endl;

        std::vector<char> variables = expression.getVariables();
        std::vector<std::pair<char, double>> listOfValues;
        listOfValues.reserve(variables.size());
        std::cout << "Введите значения переменных: " << std::endl;
        for (char c : variables) {
            double value;
            while (true) {
                std::cout << c << " = ";
                if (std::cin >> value) {
                    listOfValues.push_back(std::pair<char, double>(c, value));
                    break;
                }
                else {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Вы ввели не число!" << std::endl;
                }
            }
        }

        double result = expression.compute(listOfValues);
        std::cout << "\nРезультат выражения: " << result << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}
