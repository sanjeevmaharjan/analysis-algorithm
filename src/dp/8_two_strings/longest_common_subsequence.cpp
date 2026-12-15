/**
 * @file longest_common_subsequence.cpp
 * @brief LeetCode 1143: Longest Common Subsequence.
 *
 * Problem: Longest Common Subsequence
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/longest-common-subsequence/
 *
 * Given two strings text1 and text2, return the length of their longest common subsequence. If there is no common subsequence, return 0.
 *
 * A subsequence of a string is a new string generated from the original string with some characters (can be none) deleted without changing the relative order of the remaining characters.
 *
 * - For example, "ace" is a subsequence of "abcde".
 *
 * A common subsequence of two strings is a subsequence that is common to both strings.
 *
 *  
 *
 * Example 1:
 *
 * Input: text1 = "abcde", text2 = "ace"
 * Output: 3
 * Explanation: The longest common subsequence is "ace" and its length is 3.
 *
 * Example 2:
 *
 * Input: text1 = "abc", text2 = "abc"
 * Output: 3
 * Explanation: The longest common subsequence is "abc" and its length is 3.
 *
 * Example 3:
 *
 * Input: text1 = "abc", text2 = "def"
 * Output: 0
 * Explanation: There is no such common subsequence, so the result is 0.
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= text1.length, text2.length <= 1000
 *
 * - text1 and text2 consist of only lowercase English characters.
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * State:     dp[i,j] = length of the longest common subsequence of the
 *            prefixes text1[1..i] and text2[1..j] (1-based).
 * Recurrence: if text1[i] == text2[j], both last characters can be taken
 *            together: dp[i,j] = dp[i-1,j-1] + 1.
 *            Otherwise at most one of them is used, so drop one side:
 *            dp[i,j] = max(dp[i-1,j], dp[i,j-1]).
 * Base case: dp[0,j] = dp[i,0] = 0 - an empty prefix shares nothing.
 * Answer:    dp[n,m] for the full strings.
 *
 * Example: text1 = "abcde", text2 = "ace"
 *          dp =
 *            [0, 0, 0, 0]
 *            [0, 1, 1, 1]
 *            [0, 1, 1, 1]
 *            [0, 1, 2, 2]
 *            [0, 1, 2, 2]
 *            [0, 1, 2, 3]  ->  answer 3 ("ace").
 */
class Solution
{
public:
    int longestCommonSubsequence(std::string text1, std::string text2)
    {
        size_t n = text1.size(), m = text2.size();
        std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));

        for (size_t i = 1; i <= n; ++i)
        {
            for (size_t j = 1; j <= m; ++j)
            {
                if (text1[i - 1] == text2[j - 1])
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                else
                    dp[i][j] = std::max(dp[i - 1][j], dp[i][j - 1]);
            }
        }

        return dp[n][m];
    }
};
