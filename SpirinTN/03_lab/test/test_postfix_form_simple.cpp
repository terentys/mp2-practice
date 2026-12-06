#include "postfix_form_simple.h"

#include <stdexcept>
#include <gtest\gtest.h>

TEST(ArithmeticExpression, constructor_throws_on_empty_expression) {
    ASSERT_THROW(ArithmeticExpression(""), std::invalid_argument);
}

TEST(ArithmeticExpression, constructor_throws_on_invalid_first_character) {
    ASSERT_THROW(ArithmeticExpression("/A+B"), std::invalid_argument);
}

TEST(ArithmeticExpression, constructor_throws_on_invalid_last_character) {
    ASSERT_THROW(ArithmeticExpression("A+B-"), std::invalid_argument);
}

TEST(ArithmeticExpression, constructor_throws_on_closing_parenthesis_after_operatorn) {
    ASSERT_THROW(ArithmeticExpression("(A+B*)-C"), std::invalid_argument);
}

TEST(ArithmeticExpression, constructor_throws_on_operator_after_opening_parenthesis) {
    ASSERT_THROW(ArithmeticExpression("A+(/B-C)"), std::invalid_argument);
}

TEST(ArithmeticExpression, constructor_throws_on_two_operators_in_a_row) {
    ASSERT_THROW(ArithmeticExpression("A+*B"), std::invalid_argument);
}

TEST(ArithmeticExpression, constructor_throws_on_invalid_character) {
    ASSERT_THROW(ArithmeticExpression("A+.B"), std::invalid_argument);
}

TEST(ArithmeticExpression, constructor_throws_on_extra_closing_parenthesis) {
    ASSERT_THROW(ArithmeticExpression("(A+B))*C"), std::invalid_argument);
}

TEST(ArithmeticExpression, cconstructor_throws_on_unbalanced_opening_parenthesis) {
    ASSERT_THROW(ArithmeticExpression("(A+B)*(C-D"), std::invalid_argument);
}

TEST(ArithmeticExpression, constructor_throws_on_empty_parentheses) {
    ASSERT_THROW(ArithmeticExpression("A+B*()-D"), std::invalid_argument);
}

TEST(ArithmeticExpression, constructor_throws_on_missing_operator_before_parenthesis) {
    ASSERT_THROW(ArithmeticExpression("A(B-C)"), std::invalid_argument);
}

TEST(ArithmeticExpression, constructor_throws_on_missing_operator_between_operands) {
    ASSERT_THROW(ArithmeticExpression("AB"), std::invalid_argument);
}

TEST(ArithmeticExpression, constructor_accepts_valid_expression_with_all_operations) {
    ASSERT_NO_THROW(ArithmeticExpression("A+(B-C)*D-F/(G+H)"));
}

TEST(ArithmeticExpression, get_expression_returns_original) {
    ArithmeticExpression expression("A+(B-C)*D-F/(G+H)");

    EXPECT_EQ(expression.getExpression(), "A+(B-C)*D-F/(G+H)");
}

TEST(ArithmeticExpression, postfix_form_respects_left_associativity) {
    ArithmeticExpression expression("A-B-C");

    EXPECT_EQ(expression.getPostfixForm(), "AB-C-");
}

TEST(ArithmeticExpression, postfix_form_respects_operator_precedence) {
    ArithmeticExpression expression("A+B*C");

    EXPECT_EQ(expression.getPostfixForm(), "ABC*+");
}

TEST(ArithmeticExpression, postfix_form_respects_parentheses) {
    ArithmeticExpression expression("A/(B/C)");

    EXPECT_EQ(expression.getPostfixForm(), "ABC//");
}

TEST(ArithmeticExpression, postfix_form_handles_single_variable) {
    ArithmeticExpression expression("A");

    EXPECT_EQ(expression.getPostfixForm(), "A");
}

TEST(ArithmeticExpression, get_postfix_form_returns_correct) {
    ArithmeticExpression expression("A+(B-C)*D-F/(G+H)");

    EXPECT_EQ(expression.getPostfixForm(), "ABC-D*+FGH+/-");
}

TEST(ArithmeticExpression, get_variables_returns_unique) {
    ArithmeticExpression expression("A+B-C*D");

    EXPECT_EQ(expression.getVariables(), (std::vector<char>{'A','B','C','D'}));
}

TEST(ArithmeticExpression, get_variables_collapses_duplicates) {
    ArithmeticExpression expression("A+B-A*A/B");

    EXPECT_EQ(expression.getVariables(), (std::vector<char>{'A', 'B'}));
}

TEST(ArithmeticExpression, compute_throws_on_invalid_variable_name) {
    ArithmeticExpression expression("A+B/C");

    const std::vector<std::pair<char, double>> listOfValues{ {'A', 1.0}, {'B', 2.0}, {'&', 3.0}, {'C', 4.0} };

    EXPECT_THROW(expression.compute(listOfValues), std::invalid_argument);
}

TEST(ArithmeticExpression, compute_throws_on_duplicate_variable_value) {
    ArithmeticExpression expression("A+B/C");

    const std::vector<std::pair<char, double>> listOfValues{ {'A', 1.0}, {'B', 2.0}, {'B', 3.0}, {'C', 4.0} };

    EXPECT_THROW(expression.compute(listOfValues), std::invalid_argument);
}

TEST(ArithmeticExpression, compute_throws_on_missing_variable_value) {
    ArithmeticExpression expression("A+B/C");

    const std::vector<std::pair<char, double>> listOfValues{ {'A', 1.0}, {'C', 4.0} };

    EXPECT_THROW(expression.compute(listOfValues), std::invalid_argument);
}

TEST(ArithmeticExpression, compute_throws_on_division_by_zero) {
    ArithmeticExpression expression("A+B/C");

    const std::vector<std::pair<char, double>> listOfValues{ {'A', 1.0}, {'B', 2.0}, {'C', 0.0} };

    EXPECT_THROW(expression.compute(listOfValues), std::invalid_argument);
}

TEST(ArithmeticExpression, compute_returns_correct_result) {
    ArithmeticExpression expression("A+B/C");

    const std::vector<std::pair<char, double>> listOfValues{ {'A', 1.0}, {'B', 2.0}, {'C', 4.0} };

    EXPECT_EQ(expression.compute(listOfValues), 1.5);
}

TEST(ArithmeticExpression, compute_ignores_extra_variable_values) {
    ArithmeticExpression expression("A+B/C");

    const std::vector<std::pair<char, double>> listOfValues{ {'A', 1.0}, {'D', 5.0}, { 'B', 2.0 }, {'C', 4.0} };

    EXPECT_EQ(expression.compute(listOfValues), 1.5);
}
