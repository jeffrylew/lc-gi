#include <gtest/gtest.h>

#include <algorithm>
#include <iterator>
#include <random>
#include <unordered_map>
#include <vector>

//! @brief First attempt to get majority element (appears more than N/2 times)
//! @param[in] nums Vector of size N
//! @return The majority element in nums
static int majorityElementFA(const std::vector<int>& nums)
{
    //! @details https://leetcode.com/problems/majority-element
    //!
    //!          Time complexity O(N) where N = nums.size().
    //!          Space complexity O(N) in the worst case where the first N/2 - 1
    //!          elements are unique and the last N/2 + 1 elements are the same
    //!          majority element.

    const auto half_nums_size = static_cast<int>(std::ssize(nums) / 2);

    //! Map of <num, count>
    std::unordered_map<int, int> num_count;

    for (const int num : nums)
    {
        ++num_count[num];

        if (num_count[num] > half_nums_size)
        {
            return num;
        }
    }

    return 0;
}

//! @brief Brute force discussion solution
//! @param[in] nums Vector of size N
//! @return The majority element in nums
static int majorityElementDS1(const std::vector<int>& nums)
{
    //! @details https://leetcode.com/problems/majority-element/editorial
    //!
    //!          Time complexity O(N ^ 2) where N = nums.size(). The brute force
    //!          algorithm contains two nested for loops that each run for N
    //!          iterations, adding up to quadratic time complexity.
    //!          Space complexity O(1).

    const auto majority_count = static_cast<int>(std::ssize(nums) / 2);

    for (const int start_num : nums)
    {
        int curr_count {};

        for (const int curr_num : nums)
        {
            if (curr_num == start_num)
            {
                ++curr_count;
            }
        }

        if (curr_count > majority_count)
        {
            return start_num;
        }
    }

    return -1;
}

//! @brief Hashmap discussion solution
//! @param[in] nums Vector of size N
//! @return The majority element in nums
static int majorityElementDS2(const std::vector<int>& nums)
{
    //! @details https://leetcode.com/problems/majority-element/editorial
    //!
    //!          Time complexity O(N) where N = nums.size(). We iterate over
    //!          nums once and make constant time insertions.
    //!          Space complexity O(N). At most, the map can contain
    //!          N - floor(N / 2) elements. nums is guaranteed to contain a
    //!          majority element, which occupies floor(n / 2) + 1 indices in
    //!          nums at minimum. Therefore, N - (floor(N / 2) + 1) indices in
    //!          nums can be occupied by distinct elements.

    std::unordered_map<int, int> num_counts;
    for (const int num : nums)
    {
        ++num_counts[num];
    }

    for (const auto& [num, count] : num_counts)
    {
        if (count > std::ssize(nums) / 2)
        {
            return num;
        }
    }

    return 0;
}

//! @brief Sorting discussion solution
//! @param[in] nums Vector of size N
//! @return The majority element in nums
static int majorityElementDS3(const std::vector<int>& nums)
{
    //! @details https://leetcode.com/problems/majority-element/editorial
    //!
    //!          Time complexity O(N * log N) where N = nums.size(). Sorting the
    //!          vector costs O(N * log N).
    //!
    //!          Space complexity O(N) for additional linear space to copy nums.

    auto sorted_nums = nums;
    std::ranges::sort(sorted_nums);
    return sorted_nums[sorted_nums.size() / 2];
}

//! @brief Bit manipulation discussion solution
//! @param[in] nums Vector of size N
//! @return The majority element in nums
static int majorityElementDS4(const std::vector<int>& nums)
{
    //! @details https://leetcode.com/problems/majority-element/editorial
    //!
    //!          Time complexity O(N * log C) where N = nums.size() and C is the
    //!          max absolute value in nums, which is 10 ^ 5 for this problem.
    //!          We enumerate all log C bits for each number in nums.
    //!          Space complexity O(1). We count the majority of each bit in
    //!          O(1) space as it only has the two potential values 0 and 1.

    const auto nums_size = static_cast<int>(std::ssize(nums));

    int majority_element {};

    for (int bit_idx = 0; bit_idx < 32; ++bit_idx)
    {
        const int bit {1 << bit_idx};

        //! Count how many numbers have this bit set
        int bit_count {};
        for (const int num : nums)
        {
            if ((num & bit) != 0)
            {
                ++bit_count;
            }
        }

        //! If this bit is present in more than N / 2 elements
        //! then it must be set in the majority element
        if (bit_count > nums_size / 2)
        {
            majority_element |= bit;
        }
    }

    return majority_element;
}

//! @brief Randomization discussion solution
//! @param[in] nums Vector of size N
//! @return The majority element in nums
static int majorityElementDS5(const std::vector<int>& nums)
{
    //! @details https://leetcode.com/problems/majority-element/editorial
    //!
    //!          Time complexity O(infinity). It is technically possible for the
    //!          algorithm to run indefinitely if we never manage to randomly
    //!          select the major element. However, the expected runtime is
    //!          linear - the majority element is guaranteed to occupy more than
    //!          half of the vector so the expected number of iterations will be
    //!          less than it would be if the element occupied exactly half of
    //!          the vector.
    //!          Space complexity O(1).

    const auto nums_size = static_cast<int>(std::ssize(nums));
    const int  majority_count {nums_size / 2};

    //! Obtain a non-deterministic seed from the hardware/OS
    std::random_device rd;

    //! Seed the Mersenne Twister engine
    std::mt19937 gen {rd()};

    //! Define distribution
    std::uniform_int_distribution<int> nums_dist(0, nums_size - 1);

    while (true)
    {
        const int majority_element_candidate {nums[nums_dist(gen)]};

        if (std::ranges::count(nums, majority_element_candidate)
            > majority_count)
        {
            return majority_element_candidate;
        }
    }
}

//! @brief Get the majority element from nums between the lower and upper bounds
//! @param[in] nums Reference to vector of ints
//! @param[in] lower_bound_idx The lower bound index in nums to search from
//! @param[in] upper_bound_idx The upper bound index in nums to search until
//! @return The value of the majority element from nums between the bounds
[[nodiscard]] constexpr int
    majority_element_recursive(const std::vector<int>& nums,
                               int                     lower_bound_idx,
                               int                     upper_bound_idx)
{
    if (lower_bound_idx == upper_bound_idx)
    {
        return nums[lower_bound_idx];
    }

    const int mid_idx {
        lower_bound_idx + (upper_bound_idx - lower_bound_idx) / 2};
    const int left_majority_element {
        majority_element_recursive(nums, lower_bound_idx, mid_idx)};
    const int right_majority_element {
        majority_element_recursive(nums, mid_idx + 1, upper_bound_idx)};

    if (left_majority_element == right_majority_element)
    {
        return left_majority_element;
    }

    //! Count occurrences of left_majority_element and right_majority_element
    const auto left_count {
        std::ranges::count(std::next(nums.begin(), lower_bound_idx),
                           std::next(nums.begin(), upper_bound_idx + 1),
                           left_majority_element)};
    const auto right_count {
        std::ranges::count(std::next(nums.begin(), lower_bound_idx),
                           std::next(nums.begin(), upper_bound_idx + 1),
                           right_majority_element)};

    return left_count > right_count
        ? left_majority_element
        : right_majority_element;
}

//! @brief Divide and conquer discussion solution
//! @param[in] nums Vector of size N
//! @return The majority element in nums
static int majorityElementDS6(const std::vector<int>& nums)
{
    //! @details https://leetcode.com/problems/majority-element/editorial
    //!
    //!          Time complexity O(N * log N) where N = nums.size(). Each call
    //!          to majority_element_recursive performs two recursive calls on
    //!          subslices of N / 2 and two linear scans of length N. The time
    //!          complexity can be represented by the recurrence relation:
    //!          T(N) = 2 * T(N / 2) + 2N. By the master theorem, the recurrence
    //!          satisfies case 2 so T(N) = O(N * log N).
    //!          Space complexity O(log N) for stack frames due to recursion.
    //!          The algorithm cuts the vector in half at each level of
    //!          recursion so there can only be O(log N) "cuts" before the base
    //!          case of 1 is reached. The resulting recursion tree is balanced
    //!          so all paths from the root to a leaf are of length O(log N).
    //!          Because the recursion tree is traversed in a depth-first manner
    //!          the space complexity is equivalent to the length of the longest
    //!          path, which is O(log N).

    return majority_element_recursive(nums, 0, std::ssize(nums) - 1);
}

//! @brief Boyer-Moore Voting Algorithm discussion solution
//! @param[in] nums Vector of size N
//! @return The majority element in nums
static int majorityElementDS7(const std::vector<int>& nums)
{
    //! @details https://leetcode.com/problems/majority-element/editorial
    //!
    //!          Time complexity O(N) where N = nums.size(). The Boyer-Moore
    //!          voting algorithm performs constant work exactly N times.
    //!          Space complexity O(1).

    int majority_element_count {};
    int candidate_element {};

    for (const int num : nums)
    {
        if (majority_element_count == 0)
        {
            candidate_element = num;
        }

        majority_element_count += (num == candidate_element) ? 1 : -1;
    }

    return candidate_element;
}

TEST(MajorityElementTest, SampleTest1)
{
    const std::vector<int> nums {3, 2, 3};

    EXPECT_EQ(3, majorityElementFA(nums));
    EXPECT_EQ(3, majorityElementDS1(nums));
    EXPECT_EQ(3, majorityElementDS2(nums));
    EXPECT_EQ(3, majorityElementDS3(nums));
    EXPECT_EQ(3, majorityElementDS4(nums));
    EXPECT_EQ(3, majorityElementDS5(nums));
    EXPECT_EQ(3, majorityElementDS6(nums));
    EXPECT_EQ(3, majorityElementDS7(nums));
}

TEST(MajorityElementTest, SampleTest2)
{
    const std::vector<int> nums {2, 2, 1, 1, 1, 2, 2};

    EXPECT_EQ(2, majorityElementFA(nums));
    EXPECT_EQ(2, majorityElementDS1(nums));
    EXPECT_EQ(2, majorityElementDS2(nums));
    EXPECT_EQ(2, majorityElementDS3(nums));
    EXPECT_EQ(2, majorityElementDS4(nums));
    EXPECT_EQ(2, majorityElementDS5(nums));
    EXPECT_EQ(2, majorityElementDS6(nums));
    EXPECT_EQ(2, majorityElementDS7(nums));
}
