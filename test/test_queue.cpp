#include "translator.h"

#include <gtest.h>

#include <string>

template <typename T>
class QueueContract : public ::testing::Test {};

typedef ::testing::Types<Queue<int>, TwoStackQueue<int>> QueueImplementations;
TYPED_TEST_CASE(QueueContract, QueueImplementations);

TYPED_TEST(QueueContract, default_queue_is_empty_and_capacity_is_checked) {
    TypeParam queue;

    EXPECT_TRUE(queue.is_empty());
    EXPECT_EQ(0, queue.size());
    EXPECT_THROW(TypeParam invalid(0), std::invalid_argument);
}

TYPED_TEST(QueueContract, uses_fifo_order) {
    TypeParam queue(3);
    queue.push(1);
    queue.push(2);
    queue.push(3);

    EXPECT_EQ(1, queue.front());
    queue.pop();
    EXPECT_EQ(2, queue.front());
    queue.pop();
    EXPECT_EQ(3, queue.front());
}

TYPED_TEST(QueueContract, empty_and_full_operations_are_checked) {
    TypeParam queue(1);

    EXPECT_THROW(queue.front(), std::out_of_range);
    EXPECT_THROW(queue.pop(), std::out_of_range);

    queue.push(1);
    EXPECT_TRUE(queue.is_full());
    EXPECT_THROW(queue.push(2), std::overflow_error);
}

TYPED_TEST(QueueContract, can_be_reused_cleared_and_copied) {
    TypeParam queue(3);
    queue.push(1);
    queue.push(2);
    queue.push(3);
    queue.pop();
    queue.push(4);

    TypeParam copy(queue);
    queue.clear();
    EXPECT_TRUE(queue.is_empty());

    for (int expected = 2; expected <= 4; ++expected) {
        ASSERT_EQ(expected, copy.front());
        copy.pop();
    }
}

TEST(CircularQueue, reuses_freed_cells) {
    CircularQueue<int> queue(2);

    for (int i = 0; i < 20; ++i) {
        queue.push(i);
        EXPECT_EQ(i, queue.front());
        queue.pop();
    }
    EXPECT_TRUE(queue.is_empty());
}

TEST(TwoStackQueue, supports_strings) {
    QueueOnTwoStacks<std::string> queue(2);
    queue.push("first");
    queue.push("second");

    EXPECT_EQ("first", queue.front());
    queue.pop();
    EXPECT_EQ("second", queue.front());
}
