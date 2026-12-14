#include <gtest/gtest.h>

//! @brief First attempt to get the number of prime numbers that are less than n
//! @param[in] n The number that all primes numbers must be strictly less than
//! @return The number of prime numbers that are strictly less than n
static int countPrimesFA(int n)
{
    //! @details https://leetcode.com/problems/count-primes/description

    //! @todo
}

TEST(CountPrimesTest, SampleTest1)
{
    //! There are four prime numbers less than 10. They are 2, 3, 5, and 7.
    EXPECT_EQ(4, countPrimesFA(10));
}

TEST(CountPrimesTest, SampleTest2)
{
    EXPECT_EQ(0, countPrimesFA(0));
}

TEST(CountPrimesTest, SampleTest3)
{
    EXPECT_EQ(0, countPrimesFA(1));
}
