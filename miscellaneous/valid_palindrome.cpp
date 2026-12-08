#include <gtest/gtest.h>

#include <cctype>
#include <string>

//! @brief First attempt to check if s is a palindrome
//! @param[in] s String containing uppercase, lowercase, non-alphanumeric chars
//! @return True if s is a palindrome, else false
static bool isPalindromeFA(std::string s)
{
    //! @details https://leetcode.com/explore/interview/card/facebook/5
    //!          /array-and-strings/288/

    const auto num_chars = static_cast<int>(std::ssize(s));
    int        left_idx {};
    int        right_idx {num_chars - 1};

    constexpr auto to_uc = [&s](char s_idx) -> unsigned char {
        return static_cast<unsigned char>(s[s_idx]);
    };

    while (left_idx < right_idx)
    {
        while (!std::isalphanum(to_uc(left_idx)) && left_idx < num_chars)
        {
            ++left_idx;
        }

        while (!std::isalphanum(to_uc(right_idx)) && right_idx > -1)
        {
            --right_idx;
        }

        if (left_idx == num_chars && right_idx == -1)
        {
            return true;
        }

        if (left_idx > right_idx)
        {
            return false;
        }

        if (left_idx == right_idx)
        {
            return true;
        }

        if (std::tolower(to_uc(left_idx)) != std::tolower(to_uc(right_idx)))
        {
            return false;
        }

        ++left_idx;
        --right_idx;
    }

    return std::tolower(to_uc(left_idx)) == std::tolower(to_uc(right_idx));
}

TEST(IsPalindromeTest, SampleTest1)
{
    EXPECT_TRUE(isPalidromeFA("A man, a plan, a canal: Panama"));
}

TEST(IsPalindromeTest, SampleTest2)
{
    EXPECT_FALSE(isPalindromeFA("race a car"));
}

TEST(IsPalindromeTest, SampleTest3)
{
    EXPECT_TRUE(isPalindromeFA(" "));
}
