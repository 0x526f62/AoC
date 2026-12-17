#include <gtest/gtest.h>
#include "common.hpp"
// Include the header file that contains the smallestof function

TEST(SmallestofTest, SingleArgument)
{
    EXPECT_EQ(smallestof(5), 5);
}

TEST(SmallestofTest, MultipleArguments)
{
    EXPECT_EQ(smallestof(5, 3, 8, 2), 2);
}

TEST(SmallestofTest, NegativeIntegers)
{
    EXPECT_EQ(smallestof(-5, -3, -8, -2), -8);
}

// Add more test cases as needed

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
