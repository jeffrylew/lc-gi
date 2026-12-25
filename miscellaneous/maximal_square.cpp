#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <queue>
#include <utility>
#include <vector>

//! @brief First attempt to find largest square containing only 1's
//! @param[in] matrix An m x n binary matrix filled with 0's and 1's
//! @return The area of the largest square containing only 1's
static int maximalSquareFA(const std::vector<std::vector<char>>& matrix)
{
    //! @details https://leetcode.com/problems/maximal-square/description

    const auto num_rows = static_cast<int>(std::ssize(matrix));
    const auto num_cols = static_cast<int>(std::ssize(matrix[0]));

    constexpr auto is_one = [](char ch) { return ch == '1'; };

    if (num_rows == 1 && num_cols == 1)
    {
        return is_one(matrix[0][0]) ? 1 : 0;
    }

    if (num_rows == 1)
    {
        return std::ranges::any_of(matrix[0], is_one) ? 1 : 0;
    }

    if (num_cols == 1)
    {
        return std::ranges::any_of(
            matrix, is_one, [](const std::vector<char>& row) { return row[0]; })
                ? 1 : 0;
    }

    auto mutable_matrix = matrix;

    int max_ones {1};

    int min_row {};
    int max_row {};
    int min_col {};
    int max_col {};

    const std::array<std::pair<int, int>, 8> neighbors {
        {0, -1}, {-1, -1}, {-1, 0}, {-1, 1}, {0, 1}, {1, 1}, {1, 0}, {1, -1}};

    std::queue<std::pair<int, int>> coord_queue;

    constexpr auto is_valid = [&](int row, int col) {
        return row >= 0 && row < num_rows && col >= 0 && col < num_cols;
    };

    const auto calc_area_of_square = [&](int row, int col) {
        int curr_ones {};

        coord_queue.emplace(row, col);

        while (!coord_queue.empty())
        {
            const auto [curr_row, curr_col] = coord_queue.front();
            coord_queue.pop();
            mutable_matrix[curr_row][curr_col] = '0';
            ++curr_ones;

            for (const auto& [drow, dcol] : neighbors)
            {
                const int next_row {curr_row + drow};
                const int next_col {curr_col + dcol};

                if (is_valid(next_row, next_col)
                    && is_one(mutable_matrix[next_row][next_col]))
                {
                    coord_queue.emplace(next_row, next_col);
                }
            }
        }

        return curr_ones;
    };
    
    for (int row = 0; row < num_rows; ++row)
    {
        for (int col = 0; col < num_cols; ++col)
        {
            auto& curr_cell = mutable_matrix[row][col];
            if (curr_cell == '0')
            {
                continue;
            }

            //! Not sure how to do BFS for a square region
            const int num_ones_in_region {calc_area_of_square(row, col)};
            if (num_ones_in_region > max_ones)
            {
                max_ones = num_ones_in_region;
            }
        }
    }

    return max_ones;
}

//! @brief Brute force discussion solution
//! @param[in] matrix An m x n binary matrix filled with 0's and 1's
//! @return The area of the largest square containing only 1's
static int maximalSquareDS1(const std::vector<std::vector<char>>& matrix)
{
    //! @details https://leetcode.com/problems/maximal-square/editorial
    //!
    //!          Time complexity O((R * C) ^ 2) where R = matrix.size() (number
    //!          of rows) and C = matrix[0].size() (number of columns). In the
    //!          worst case, we need to traverse the matrix for every '1'.
    //!          Space complexity O(1).

    const auto num_rows = static_cast<int>(std::ssize(matrix));
    const auto num_cols = static_cast<int>(std::ssize(matrix[0]));

    int max_square_size {};

    for (int row = 0; row < num_rows; ++row)
    {
        for (int col = 0; col < num_cols; ++col)
        {
            if (matrix[row][col] == '0')
            {
                continue;
            }

            int  curr_square_size {1};
            bool all_elements_are_one {true};

            while (curr_square_size + row < num_rows
                   && curr_square_size + col < num_cols
                   && all_elements_are_one)
            {
                for (int next_col = col;
                     next_col <= curr_square_size + col;
                     ++next_col)
                {
                    if (matrix[curr_square_size + row][next_col] == '0')
                    {
                        all_elements_are_one = false;
                        break;
                    }
                }

                for (int next_row = row;
                     next_row <= curr_square_size + row;
                     ++next_row)
                {
                    if (matrix[next_row][curr_square_size + col] == '0')
                    {
                        all_elements_are_one = false;
                        break;
                    }
                }

                if (all_elements_are_one)
                {
                    ++curr_square_size;
                }
            }

            if (max_square_size < curr_square_size)
            {
                max_square_size = curr_square_size;
            }
        }
    }

    return max_square_size * max_square_size;
}

//! @brief Dynamic programming discussion solution
//! @param[in] matrix An m x n binary matrix filled with 0's and 1's
//! @return The area of the largest square containing only 1's
static int maximalSquareDS2(const std::vector<std::vector<char>>& matrix)
{
    //! @details https://leetcode.com/problems/maximal-square/editorial
    //!
    //!          Time complexity O(R * C) where R = number of rows in matrix
    //!          (matrix.size()) and C = number of columns (matrix[0].size()).
    //!          Space complexity O(R * C) for square_side_lengths.

    const auto num_rows = static_cast<int>(std::ssize(matrix));
    const auto num_cols = static_cast<int>(std::ssize(matrix[0]));

    //! For convenience, add an extra column and row of zeros
    std::vector<std::vector<int>> square_side_lengths(
        num_rows + 1, std::vector<int>(num_cols + 1, 0));

    int max_square_length {};

    for (int row = 1; row <= num_rows; ++row)
    {
        for (int col = 1; col <= num_cols; ++col)
        {
            if (matrix[row - 1][col - 1] == '0')
            {
                continue;
            }

            square_side_lengths[row][col] =
                std::min({square_side_lengths[row][col - 1],
                          square_side_lengths[row - 1][col],
                          square_side_lengths[row - 1][col - 1]}) + 1;

            max_square_length =
                std::max(max_square_length, square_side_lengths[row][col]);
        }
    }

    return max_square_length * max_square_length;
}

//! @brief Better dynamic programming discussion solution
//! @param[in] matrix An m x n binary matrix filled with 0's and 1's
//! @return The area of the largest square containing only 1's
static int maximalSquareDS3(const std::vector<std::vector<char>>& matrix)
{
    //! @details https://leetcode.com/problems/maximal-square/editorial
    //!
    //!          Time complexity O(R * C) where R = number of rows
    //!          (matrix.size()) and C = number of columns (matrix[0].size()).
    //!          Space complexity O(C) for the square_side_lengths vector that
    //!          stores elements in a row.

    const auto num_rows = static_cast<int>(std::ssize(matrix));
    const auto num_cols = static_cast<int>(std::ssize(matrix[0]));

    std::vector<int> square_side_lengths(num_cols + 1, 0);

    int prev_square_length {};
    int max_square_length {};

    for (int row = 1; row <= num_rows; ++row)
    {
        for (int col = 1; col <= num_cols; ++col)
        {
            const int curr_square_length {square_side_lengths[col]};

            if (matrix[row - 1][col - 1] == '1')
            {
                square_side_lengths[col] =
                    std::min({square_side_lengths[col - 1],
                              square_side_lengths[col],
                              prev_square_length}) + 1;

                max_square_length =
                    std::max(max_square_length, square_side_lengths[col]);
            }
            else
            {
                square_side_lengths[col] = 0;
            }

            prev_square_length = curr_square_length;
        }
    }

    return max_square_length * max_square_length;
}

TEST(MaximalSquareTest, SampleTest1)
{
    /*
     1 0 1 0 0
     1 0 1 1 1
     1 1 1 1 1
     1 0 0 1 0
     */
    const std::vector<std::vector<char>> matrix {
        {'1', '0', '1', '0', '0'},
        {'1', '0', '1', '1', '1'},
        {'1', '1', '1', '1', '1'},
        {'1', '0', '0', '1', '0'}};

    // EXPECT_EQ(4, maximalSquareFA(matrix));
    EXPECT_EQ(4, maximalSquareDS1(matrix));
    EXPECT_EQ(4, maximalSquareDS2(matrix));
    EXPECT_EQ(4, maximalSquareDS3(matrix));
}

TEST(MaximalSquareTest, SampleTest2)
{
    /*
     0 1
     1 0
     */
    const std::vector<std::vector<char>> matrix {{'0', '1'}, {'1', '0'}};

    EXPECT_EQ(1, maximalSquareFA(matrix));
    EXPECT_EQ(1, maximalSquareDS1(matrix));
    EXPECT_EQ(1, maximalSquareDS2(matrix));
    EXPECT_EQ(1, maximalSquareDS3(matrix));
}

TEST(MaximalSquareTest, SampleTest3)
{
    const std::vector<std::vector<char>> matrix {{'0'}};

    EXPECT_EQ(0, maximalSquareFA(matrix));
    EXPECT_EQ(0, maximalSquareDS1(matrix));
    EXPECT_EQ(0, maximalSquareDS2(matrix));
    EXPECT_EQ(0, maximalSquareDS3(matrix));
}
