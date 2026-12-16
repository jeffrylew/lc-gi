#include <gtest/gtest.h>

#include <cmath>
#include <vector>

//! @brief Sieve of Eratosthenes discussion solution
//! @param[in] n The number that all primes numbers must be strictly less than
//! @return The number of prime numbers that are strictly less than n
static int countPrimesDS(int n)
{
    //! @details https://leetcode.com/problems/count-primes/description
    //!
    //!          Time complexity O(sqrt(n) * log(log n) + n). The +n is from
    //!          calculating the answer after the main algorithm. The sqrt(n)
    //!          comes from the outer loop. Every time we find a prime, we cross
    //!          out multiples of that prime. How many iterations do we perform
    //!          for each prime number? It depends on how many multiples of that
    //!          number are lower than n. Look at a rough estimate of these
    //!          values for all the primes:
    //!          For 2, we have to cross out n / 2 numbers.
    //!          For 3, we have to cross out n / 3 numbers.
    //!          For 5, we have to cross out n / 5 numbers.
    //!          ... etc. for each prime less than n.
    //!          This means the time complexity of crossing out is
    //!          O(n/2 + n/3 + n/5 + ... + n/(last prime < n)). This is bounded
    //!          by O(log(log n)).
    //!          Space complexity O(n) for the vector to track primes and their
    //!          multiples.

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
