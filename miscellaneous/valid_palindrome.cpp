#include <gtest/gtest.h>

#include <algorithm>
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

    const auto to_uc = [&s](char s_idx) -> unsigned char {
        return static_cast<unsigned char>(s[s_idx]);
    };

    while (left_idx < right_idx)
    {
        if (!std::isalnum(to_uc(left_idx)))
        {
            ++left_idx;
            continue;
        }

        if (!std::isalnum(to_uc(right_idx)))
        {
            --right_idx;
            continue;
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

//! @brief Compare with reverse discussion solution
//! @param[in] s String containing uppercase, lowercase, non-alphanumeric chars
//! @return True if s is a palindrome, else false
static bool isPalindromeDS1(std::string s)
{
    //! @details https://leetcode.com/problems/valid-palindrome/editorial/
    //!
    //!          Time complexity O(N) where N = s.size(). We iterate through the
    //!          string to filter out non-alphanumeric chars, convert remaining
    //!          chars to lower-case, construct the reversed string, and compare
    //!          the two strings.
    //!          Space complexity O(N) to store filtered and reversed strings.

    std::string filtered_str;
    std::string reversed_str;

    for (const char ch : s)
    {
        const auto unsigned_ch = static_cast<unsigned char>(ch);

        if (std::isalnum(unsigned_ch) != 0)
        {
            filtered_str += static_cast<char>(std::tolower(unsigned_ch));
        }
    }

    reversed_str.resize(filtered_str.size());
    std::ranges::reverse_copy(filtered_str, reversed_str.begin());

    return filtered_str == reversed_str;
}

//! @brief Compare with reverse discussion solution
//! @param[in] s String containing uppercase, lowercase, non-alphanumeric chars
//! @return True if s is a palindrome, else false
static bool isPalindromeDS2(std::string s)
{
    //! @details https://leetcode.com/problems/valid-palindrome/editorial/
    //!
    //!          Time complexity O(N) where N = s.size(). We traverse over each
    //!          character at-most once until the two pointers meet near the
    //!          middle or when we break and return early.
    //!          Space complexity O(1).

    int  left_idx {};
    auto right_idx = static_cast<int>(std::ssize(s)) - 1;

    while (left_idx < right_idx)
    {
        while (left_idx < right_idx
               && !std::isalnum(static_cast<unsigned char>(s[left_idx])))
        {
            ++left_idx;
        }

        while (left_idx < right_idx
               && !std::isalnum(static_cast<unsigned char>(s[right_idx])))
        {
            --right_idx;
        }

        if (std::tolower(static_cast<unsigned char>(s[left_idx]))
            != std::tolower(static_cast<unsigned char>(s[right_idx])))
        {
            return false;
        }

        ++left_idx;
        --right_idx;
    }

    return true;
}

TEST(IsPalindromeTest, SampleTest1)
{
    // EXPECT_TRUE(isPalidromeFA("A man, a plan, a canal: Panama"));
    EXPECT_TRUE(isPalidromeDS1("A man, a plan, a canal: Panama"));
    EXPECT_TRUE(isPalidromeDS2("A man, a plan, a canal: Panama"));
}

TEST(IsPalindromeTest, SampleTest2)
{
    // EXPECT_FALSE(isPalindromeFA("race a car"));
    EXPECT_FALSE(isPalindromeDS1("race a car"));
    EXPECT_FALSE(isPalindromeDS2("race a car"));
}

TEST(IsPalindromeTest, SampleTest3)
{
    // EXPECT_TRUE(isPalindromeFA(" "));
    EXPECT_TRUE(isPalindromeDS1(" "));
    EXPECT_TRUE(isPalindromeDS2(" "));
}
