#include <gtest/gtest.h>

#include <algorithm>
#include <vector>

//! @brief First attempt to merge nums1 and nums2 in non-decreasing order
//! @param[in, out] nums1 The input and eventual output vector of m + m elements
//! @param[in]      m     The number of elements in nums1
//! @param[in]      nums2 Reference to an input vector of non-decreasing ints
//! @param[in]      n     The number of elements in nums2
static void mergeFA(std::vector<int>& nums1,
                    int               m,
                    std::vector<int>& nums2,
                    int               n)
{
    //! @details https://leetcode.com/problems/merge-sorted-array/description/
    //!
    //!          Time complexity O(m + n) to loop through nums1 and nums2.
    //!          Space complexity O(1) for reusing input nums1.

    if (n == 0)
    {
        return;
    }

    const auto nums1_size = static_cast<int>(std::ssize(nums1));
    int        merge_idx {nums1_size - 1};

    int idx1 {m - 1};
    int idx2 {n - 1};

    while (idx1 >= 0 && idx2 >= 0 && merge_idx >= 0)
    {
        if (nums1[idx1] < nums2[idx2])
        {
            nums1[merge_idx] = nums2[idx2];
            --idx2;
        }
        else if (nums1[idx1] > nums2[idx2])
        {
            nums1[merge_idx] = nums1[idx1];
            --idx1;
        }
        else
        {
            nums1[merge_idx] = nums2[idx2];
            --merge_idx;
            --idx2;

            nums1[merge_idx] = nums1[idx1];
            --idx1;
        }

        --merge_idx;
    }

    while (idx1 >= 0 && merge_idx >= 0)
    {
        nums1[merge_idx] = nums1[idx1];
        --merge_idx;
        --idx1;
    }

    while (idx2 >= 0 && merge_idx >= 0)
    {
        nums1[merge_idx] = nums2[idx2];
        --merge_idx;
        --idx2;
    }
}

//! @brief Merge and sort discussion solution
//! @param[in, out] nums1 The input and eventual output vector of m + m elements
//! @param[in]      m     The number of elements in nums1
//! @param[in]      nums2 Reference to an input vector of non-decreasing ints
//! @param[in]      n     The number of elements in nums2
static void mergeDS1(std::vector<int>& nums1,
                     int               m,
                     std::vector<int>& nums2,
                     int               n)
{
    //! @details https://leetcode.com/problems/merge-sorted-array/editorial/
    //!
    //!          Time complexity O((m + n) * log(m + n)) for sorting a vector of
    //!          size m + n.
    //!          Space complexity O(n).

    for (int idx2 = 0; idx2 < n; ++idx2)
    {
        nums1[m + idx2] = nums2[idx2];
    }

    std::ranges::sort(nums1);
}

//! @brief Three pointers from beginning discussion solution
//! @param[in, out] nums1 The input and eventual output vector of m + m elements
//! @param[in]      m     The number of elements in nums1
//! @param[in]      nums2 Reference to an input vector of non-decreasing ints
//! @param[in]      n     The number of elements in nums2
static void mergeDS1(std::vector<int>& nums1,
                     int               m,
                     std::vector<int>& nums2,
                     int               n)
{
    //! @details https://leetcode.com/problems/merge-sorted-array/editorial/
    //!
    //!          Time complexity O(m + n).
    //!          Space complexity O(m) for the nums1_copy vector.

    std::vector<int> nums1_copy(nums1.begin(), nums1.begin() + m);

    //! Read pointers for nums1_copy and nums2
    int nums1_copy_idx {};
    int nums2_idx {};

    //! Compare elements from nums1_copy and nums2. Write the smallest to nums1.
    for (int nums1_idx = 0; nums1_idx < m + n; ++nums1_idx)
    {
        //! Need to check nums1_copy_idx and nums2_idx aren't out of bounds
        if (nums2_idx >= n
            || (nums1_copy_idx < m
                && nums1_copy[nums1_copy_idx] < nums2[nums2_idx]))
        {
            nums1[nums1_idx] = nums1_copy[nums1_copy_idx];
            ++nums1_copy_idx;
        }
        else
        {
            nums1[nums1_idx] = nums2[nums2_idx];
            ++nums2_idx;
        }
    }
}

TEST(MergeTest, SampleTest1)
{
    constexpr int    m {3};
    constexpr int    n {3};
    std::vector<int> nums1_FA {1, 2, 3, 0, 0, 0};
    std::vector<int> nums2_FA {2, 5, 6};

    //! These elements are from nums1_FA:  \/ \/    \/
    const std::vector<int> expected_output {1, 2, 2, 3, 5, 6};

    mergeFA(nums1_FA, m, nums2_FA, n);
    EXPECT_EQ(expected_output, nums1_FA);

    std::vector<int> nums1_DS1 {1, 2, 3, 0, 0, 0};
    std::vector<int> nums2_DS1 {2, 5, 6};
    mergeDS1(nums1_DS1, m, nums2_DS1, n);
    EXPECT_EQ(expected_output, nums1_DS1);

    std::vector<int> nums1_DS2 {1, 2, 3, 0, 0, 0};
    std::vector<int> nums2_DS2 {2, 5, 6};
    mergeDS2(nums1_DS2, m, nums2_DS2, n);
    EXPECT_EQ(expected_output, nums1_DS2);
}

TEST(MergeTest, SampleTest2)
{
    constexpr int    m {1};
    constexpr int    n {0};
    std::vector<int> nums1_FA {1};
    std::vector<int> nums2_FA {};

    const std::vector<int> expected_output {1};

    mergeFA(nums1_FA, m, nums2_FA, n);
    EXPECT_EQ(expected_output, nums1_FA);

    std::vector<int> nums1_DS1 {1};
    std::vector<int> nums2_DS1 {};
    mergeDS1(nums1_DS1, m, nums2_DS1, n);
    EXPECT_EQ(expected_output, nums1_DS1);

    std::vector<int> nums1_DS2 {1};
    std::vector<int> nums2_DS2 {};
    mergeDS2(nums1_DS2, m, nums2_DS2, n);
    EXPECT_EQ(expected_output, nums1_DS2);
}

TEST(MergeTest, SampleTest3)
{
    constexpr int    m {0};
    constexpr int    n {1};
    std::vector<int> nums1_FA {0};
    std::vector<int> nums2_FA {1};

    const std::vector<int> expected_output {1};

    mergeFA(nums1_FA, m, nums2_FA, n);
    EXPECT_EQ(expected_output, nums1_FA);

    std::vector<int> nums1_DS1 {0};
    std::vector<int> nums2_DS1 {1};
    mergeDS1(nums1_DS1, m, nums2_DS1, n);
    EXPECT_EQ(expected_output, nums1_DS1);

    std::vector<int> nums1_DS2 {0};
    std::vector<int> nums2_DS2 {1};
    mergeDS2(nums1_DS2, m, nums2_DS2, n);
    EXPECT_EQ(expected_output, nums1_DS2);
}
