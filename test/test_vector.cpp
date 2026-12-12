#include "translator.h"

#include <gtest.h>

TEST(Vector, can_create_empty_and_sized_vectors) {
    Vector<int> empty;
    Vector<int> values(3);

    EXPECT_TRUE(empty.is_empty());
    EXPECT_EQ(3, values.size());
    EXPECT_EQ(0, values[0]);
}

TEST(Vector, can_read_write_and_check_bounds) {
    Vector<int> values(2);
    values[0] = 10;
    values[1] = 20;

    EXPECT_EQ(10, values[0]);
    EXPECT_EQ(20, values[1]);
    EXPECT_THROW(values[2], std::out_of_range);
}

TEST(Vector, push_pop_top_and_expand) {
    Vector<int> values;
    for (int i = 0; i < 100; ++i)
        values.push_back(i);

    EXPECT_EQ(100, values.size());
    EXPECT_EQ(99, values.top());
    values.pop_back();
    EXPECT_EQ(98, values.top());
}

TEST(Vector, copy_and_assignment_are_independent) {
    Vector<int> original(2);
    original[0] = 42;

    Vector<int> copy(original);
    copy[0] = 7;
    EXPECT_EQ(42, original[0]);

    Vector<int> assigned;
    assigned = original;
    EXPECT_EQ(42, assigned[0]);
}

TEST(Vector, errors_are_handled) {
    Vector<int> values;

    EXPECT_THROW(values.top(), std::out_of_range);
    EXPECT_THROW(values.pop_back(), std::out_of_range);
    EXPECT_THROW(Vector<int> huge(MAX_VECTOR_SIZE + 1), std::out_of_range);
}
