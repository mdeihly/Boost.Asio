#include <gtest/gtest.h>

TEST(HelloTest, BasicAssertions)
{
    EXPECT_EQ(7 * 6, 42);
}

TEST(HelloTest, StringComparison)
{
    EXPECT_STRNE("hello", "world");
}

TEST(HelloTest, BooleanCheck)
{
    EXPECT_TRUE(true);
}