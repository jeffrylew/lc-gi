#include <gtest/gtest.h>

#include <random>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

/*
 * This is the Master's API, do not implement it
 *
class Master
{
public:
    int guess(std::string word);
};
 */

[[nodiscard]] constexpr int
    get_num_matches(std::string_view word1, std::string_view word2)
{
    int num_matches {};

    for (int idx = 0; idx < std::ssize(word1); ++idx)
    {
        if (word1[idx] == word2[idx])
        {
            ++num_matches;
        }
    }

    return num_matches;
}

//! @brief Guess the word discussion solution
//! @param[in]      words  Reference to a vector of unique six letter words
//! @param[in, out] master Reference to helper object Master
static void findSecretWordDS1(const std::vector<std::string>& words,
                              Master&                         master)
{
    //! @details leetcode.com/explore/interview/card/google/66/others-4/3104
    //!
    //!          Time complexity O(10 * N) = O(N) since the loop runs 10 times
    //!          or less and in each iteration, we traverse the word list.
    //!          Space complexity O(10 * N) = O(N).

    //! Obtain a random seed from the hardward
    std::random_device rd;

    //! Initialize the Mersenne Twister engine with the seed
    std::mt19937 gen(rd());

    std::vector<std::string> candidate_words;

    auto word_list = words;
    int  num_matching_chars {};

    for (int attempt = 0; attempt < 30 && num_matching_chars != 6; ++attempt)
    {
        const auto num_words = static_cast<int>(std::ssize(word_list));

        //! Define the inclusive range
        std::uniform_int_distribution<int> distrib(0, num_words - 1);

        const auto& guess_word = word_list[distrib(gen)];
        num_matching_chars     = master.guess(guess_word);

        for (auto& word : word_list)
        {
            if (word != guess_word
                && num_matching_chars == get_num_matches(guess_word, word))
            {
                candidate_words.push_back(std::move(word));
            }
        }

        word_list = std::move(candidate_words);
        candidate_words.clear();
    }
}

//! @brief Guess the word Minimax discussion solution
//! @param[in]      words  Reference to a vector of unique six letter words
//! @param[in, out] master Reference to helper object Master
static void findSecretWordDS2(const std::vector<std::string>& words,
                              Master&                         master)
{
    //! @details https://leetcode.com/problems/guess-the-word/solutions/133862
    //!          /Random-Guess-and-Minimax-Guess-with-Comparison/
    //!
    //!          Time complexity O(N ^ 2) where N = words.size().
    //!          Space complexity O(N).

    auto word_list1 = words;
    int  num_matching_chars {};

    for (int attempt = 0; attempt < 10 && num_matching_chars < 6; ++attempt)
    {
        std::unordered_map<std::string_view, int> word_counts;

        for (std::string_view word1 : word_list1)
        {
            for (std::string_view word2 : word_list1)
            {
                if (get_num_matches(word1, word2) == 0)
                {
                    ++word_counts[word1];
                }
            }
        }

        std::pair<std::string_view, int> minimax {
            std::string_view {word_list1[0]}, 1000};

        for (std::string_view word : word_list1)
        {
            if (word_counts[word] <= minimax.second)
            {
                minimax = std::make_pair(word, word_counts[word]);
            }
        }

        num_matching_chars = master.guess(std::string {minimax.first});

        std::vector<std::string> word_list2;
        for (const auto& word : word_list1)
        {
            if (get_num_matches(minimax.first, word) == num_matching_chars)
            {
                word_list2.push_back(word);
            }
        }

        word_list1 = word_list2;
    }
}

//! @brief Count the occurrence of characters discussion solution
//! @param[in]      words  Reference to a vector of unique six letter words
//! @param[in, out] master Reference to helper object Master
static void findSecretWordDS3(const std::vector<std::string>& words,
                              Master&                         master)
{
    //! @details https://leetcode.com/problems/guess-the-word/solutions/133862
    //!          /Random-Guess-and-Minimax-Guess-with-Comparison/
    //!
    //!          Time complexity O(N) where N = words.size().
    //!          Space complexity O(N).

    auto word_list1 = words;
    int  num_matching_chars {};
    int  best_score {};

    for (int attempt = 0; attempt < 10 && num_matching_chars < 6; ++attempt)
    {
        int word_counts[6][26] {};

        for (const auto& word : word_list1)
        {
            for (int guess_idx = 0; guess_idx < 6; ++guess_idx)
            {
                ++word_counts[guess_idx][word[guess_idx] - 'a'];
            }
        }

        best_score = 0;
        std::string_view word_guess {words[0]};

        for (const auto& word : word_list1)
        {
            int curr_score {};

            for (int guess_idx = 0; guess_idx < 6; ++guess_idx)
            {
                curr_score += word_counts[guess_idx][word[guess_idx] - 'a'];
            }

            if (curr_score > best_score)
            {
                word_guess = word;
                best_score = curr_score;
            }
        }

        num_matching_chars = master.guess(std::string {word_guess});
        std::vector<std::string word_list2;

        for (const auto& word : word_list1)
        {
            if (get_num_matches(word_guess, word) == num_matching_chars)
            {
                word_list2.push_back(word);
            }
        }

        word_list1 = word_list2;
    }
}
