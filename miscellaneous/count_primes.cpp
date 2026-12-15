#include <gtest/gtest.h>

#include <cmath>
#include <vector>

//! @brief Sieve of Eratosthenes discussion solution
//! @param[in] n The number that all primes numbers must be strictly less than
//! @return The number of prime numbers that are strictly less than n
static int countPrimesDS(int n)
{
    //! @details https://leetcode.com/problems/count-primes/description

    if (n <= 2)
    {
        return 0;
    }

    std::vector<bool> numbers(n, true);

    for (int p = 2; p <= std::sqrt(n); ++p)
    {
        if (!numbers[p])
        {
            continue;
        }

        for (int idx = p * p; idx < n; idx += p)
        {
            numbers[idx] = false;
        }
    }

    int number_of_primes {};

    for (int num = 2; num < n; ++num)
    {
        if (numbers[num])
        {
            ++number_of_primes;
        }
    }

    return number_of_primes;
}

TEST(CountPrimesTest, SampleTest1)
{
    //! There are four prime numbers less than 10. They are 2, 3, 5, and 7.
    EXPECT_EQ(4, countPrimesDS(10));
}

TEST(CountPrimesTest, SampleTest2)
{
    EXPECT_EQ(0, countPrimesDS(0));
}

TEST(CountPrimesTest, SampleTest3)
{
    EXPECT_EQ(0, countPrimesDS(1));
}
