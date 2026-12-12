#include "translator.h"

#include <gtest.h>

TEST(Stack, default_stack_is_empty_and_push_adds_element) {
    Stack<int> stack;
    EXPECT_TRUE(stack.is_empty());

    stack.push(10);
    EXPECT_FALSE(stack.is_empty());
    EXPECT_EQ(10, stack.top());
}

TEST(Stack, uses_lifo_order) {
    Stack<int> stack;
    stack.push(1);
    stack.push(2);
    stack.push(3);

    EXPECT_EQ(3, stack.top());
    stack.pop();
    EXPECT_EQ(2, stack.top());
    stack.pop();
    EXPECT_EQ(1, stack.top());
}

TEST(Stack, empty_top_and_pop_throw) {
    Stack<int> stack;

    EXPECT_THROW(stack.top(), std::out_of_range);
    EXPECT_THROW(stack.pop(), std::out_of_range);
}

TEST(Stack, copy_is_independent) {
    Stack<int> original;
    original.push(1);
    original.push(2);

    Stack<int> copy(original);
    copy.pop();

    EXPECT_EQ(2, original.top());
    EXPECT_EQ(1, copy.top());
}
