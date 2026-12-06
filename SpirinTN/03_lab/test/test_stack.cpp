#include "stack.h"

#include <stdexcept>
#include <gtest\gtest.h>

TEST(Stack, can_create_stack_with_positive_length) {
    ASSERT_NO_THROW(Stack<char> st(5));
}

TEST(Stack, cant_create_too_large_stack) {
    ASSERT_ANY_THROW(Stack<char> st(MAX_STACK_SIZE + 1));
}

TEST(Stack, throws_when_create_stack_with_zero_length) {
    ASSERT_ANY_THROW(Stack<char> st(0));
}

TEST(Stack, throws_when_create_stack_with_negative_length) {
    ASSERT_ANY_THROW(Stack<char> st(-5));
}

TEST(Stack, can_create_copied_stack) {
    Stack<char> st1(4);

    ASSERT_NO_THROW(Stack<char> st2(st1));
}

TEST(Stack, can_stack_get_capacity) {
    Stack<char> st(4);

    EXPECT_EQ(4, st.capacity());
}

TEST(Stack, can_stack_get_size) {
    Stack<char> st(4);
    
    st.push('+');
    st.push('-');

    EXPECT_EQ(2, st.size());
}

TEST(Stack, stack_is_empty_on_construction) {
    Stack<char> st(2);

    EXPECT_TRUE(st.isEmpty());
}

TEST(Stack, stack_is_not_empty_after_push) {
    Stack<char> st(2);
    st.push('+');

    EXPECT_FALSE(st.isEmpty());
}

TEST(Stack, stack_is_empty_after_pop) {
    Stack<char> st(2);
    st.push('+');
    st.pop();

    EXPECT_TRUE(st.isEmpty());
}

TEST(Stack, stack_is_not_full_on_construction) {
    Stack<char> st(2);

    EXPECT_FALSE(st.isFull());
}

TEST(Stack, stack_is_full_at_capacity) {
    Stack<char> st(2);
    st.push('+');
    st.push('+');

    EXPECT_TRUE(st.isFull());
}

TEST(Stack, stack_is_not_full_after_pop) {
    Stack<char> st(2);
    st.push('+');
    st.push('+');
    st.pop();

    EXPECT_FALSE(st.isFull());
}

TEST(Stack, can_stack_push_elem) {
    Stack<char> st(2);

    st.push('+');
    st.push('-');

    EXPECT_EQ(st.size(), 2);
    EXPECT_EQ(st.top(), '-');
}

TEST(Stack, push_elem_to_full_stack_throws) {
    Stack<char> st(2);

    st.push('+');
    st.push('-');

    EXPECT_THROW(st.push('*'), std::overflow_error);
}

TEST(Stack, can_stack_pop_elem) {
    Stack<char> st(2);

    st.push('+');
    st.push('-');
    st.pop();

    EXPECT_EQ(st.size(), 1);
    EXPECT_EQ(st.top(), '+');
}

TEST(Stack, pop_elem_in_empty_stack_throws) {
    Stack<char> st(2);

    EXPECT_THROW(st.pop(), std::underflow_error);
}

TEST(Stack, can_stack_get_top_elem) {
    Stack<char> st(2);

    st.push('*');
    st.top();

    EXPECT_EQ(st.top(), '*');
}

TEST(Stack, get_top_elem_in_empty_stack_throws) {
    Stack<char> st(2);

    EXPECT_THROW(st.top(), std::underflow_error);
}

TEST(Stack, stack_elements_in_LIFO_order) {
    Stack<char> st(4);
    st.push('+');
    st.push('-');
    st.push('*');

    EXPECT_EQ(st.top(), '*'); st.pop();
    EXPECT_EQ(st.top(), '-'); st.pop();
    EXPECT_EQ(st.top(), '+'); st.pop();
    EXPECT_TRUE(st.isEmpty());
}

TEST(Stack, copied_stack_is_equal_to_source_one) {
    Stack<char> st1(4);
    for (int i = 0; i < st1.capacity(); i++) {
        st1.push(static_cast<char>(i));
    }

    Stack<char> st2(st1);

    EXPECT_TRUE(st1 == st2);
}

TEST(Stack, copied_stack_has_its_own_memory) {
    Stack<char> st1(4);
    for (int i = 0; i < st1.capacity(); i++) {
        st1.push(static_cast<char>(i));
    }

    Stack<char> st2(st1);
    st2.pop();
    st2.push('+');

    EXPECT_TRUE(st1 != st2);
}

TEST(Stack, move_constructor_transfers_data) {
    Stack<char> st1(4);
    for (int i = 0; i < st1.capacity(); i++) {
        st1.push(static_cast<char>(i));
    }

    Stack<char> st2(std::move(st1));

    EXPECT_TRUE(st1 != st2);
}

TEST(Stack, can_assign_stack_to_itself) {
    Stack<char> st(4);
    for (int i = 0; i < st.capacity(); i++) {
        st.push(static_cast<char>(i));
    }

    ASSERT_NO_THROW(st = st);
}

TEST(Stack, can_assign_stacks_of_equal_size) {
    Stack<char> st1(4);
    for (int i = 0; i < st1.capacity(); i++) {
        st1.push(static_cast<char>(i));
    }
    Stack<char> st2(4);

    st2 = st1;

    EXPECT_TRUE(st1 == st2);
}

TEST(Stack, assign_operator_change_stack_size) {
    Stack<char> st1(8);
    Stack<char> st2(4);

    st2 = st1;

    EXPECT_EQ(st2.capacity(), 8);
}

TEST(Stack, can_assign_stack_of_different_size) {
    Stack<char> st1(4);
    for (int i = 0; i < st1.capacity(); i++) {
        st1.push(static_cast<char>(i));
    }
    Stack<char> st2(3);

    st2 = st1;

    EXPECT_TRUE(st1 == st2);
}

TEST(Stack, move_assignment_transfers_data) {
    Stack<char> st1(4);
    for (int i = 0; i < st1.capacity(); i++) {
        st1.push(static_cast<char>(i));
    }
    Stack<char> st2(4);

    st2 = std::move(st1);

    EXPECT_TRUE(st1 != st2);
}

TEST(Stack, compare_equal_stacks_return_true) {
    Stack<char> st1(4), st2(4);
    for (int i = 0; i < st1.capacity(); i++) {
        st1.push(static_cast<char>(i));
        st2.push(static_cast<char>(i));
    }
    
    EXPECT_TRUE(st1 == st2);
}

TEST(Stack, compare_different_stacks_return_false) {
    Stack<char> st1(4), st2(4);
    for (int i = 0; i < st1.capacity(); i++) {
        st1.push(static_cast<char>(i));
        st2.push(static_cast<char>(i + 1));
    }

    EXPECT_FALSE(st1 == st2);
}

TEST(Stack, compare_stack_with_itself_return_true) {
    Stack<char> st(4);
    for (int i = 0; i < st.capacity(); i++) {
        st.push(static_cast<char>(i));
    }

    EXPECT_TRUE(st == st);
}

TEST(Stack, stacks_with_different_capacity_are_not_equal) {
    Stack<char> st1(3), st2(4);

    EXPECT_FALSE(st1 == st2);
}

TEST(Stack, stacks_with_different_size_are_not_equal) {
    Stack<char> st1(4), st2(4);
    st1.push('+');
    st1.push('+');
    st2.push('+');

    EXPECT_FALSE(st1 == st2);
}

TEST(Stack, not_equal_operator_works_correctly) {
    Stack<char> st1(4), st2(4);
    for (int i = 0; i < st1.capacity(); i++) {
        st1.push(static_cast<char>(i));
        st2.push(static_cast<char>(i + 1));
    }

    EXPECT_TRUE(st1 != st2);
}
