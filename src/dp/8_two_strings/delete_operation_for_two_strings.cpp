/**
 * @file delete_operation_for_two_strings.cpp
 * @brief LeetCode 583: Delete Operation for Two Strings.
 *
 * Problem: Delete Operation for Two Strings
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/delete-operation-for-two-strings/
 *
 * Given two strings word1 and word2, return the minimum number of steps required to make word1 and word2 the same.
 *
 * In one step, you can delete exactly one character in either string.
 *
 *  
 *
 * Example 1:
 *
 * Input: word1 = "sea", word2 = "eat"
 * Output: 2
 * Explanation: You need one step to make "sea" to "ea" and another step to make "eat" to "ea".
 *
 * Example 2:
 *
 * Input: word1 = "leetcode", word2 = "etco"
 * Output: 4
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= word1.length, word2.length <= 500
 *
 * - word1 and word2 consist of only lowercase English letters.
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * State:     dp[i,j] = minimum deletions (from either string) to make
 *            the prefixes word1[1..i] and word2[1..j] equal (1-based).
 * Recurrence: if word1[i] == word2[j], keep both last characters for
 *            free: dp[i,j] = dp[i-1,j-1].
 *            Otherwise one of them must be deleted - delete word1[i]
 *            or delete word2[j], whichever is cheaper:
 *            dp[i,j] = 1 + min(dp[i-1,j], dp[i,j-1]).
 * Base case: dp[i,0] = i and dp[0,j] = j - against an empty prefix,
 *            every character must be deleted.
 * Answer:    dp[n,m] for the full strings. (Equivalently
 *            n + m - 2 * LCS, since what survives is a common
 *            subsequence.)
 *
 * Example: word1 = "sea", word2 = "eat"
 *          dp =
 *            [0, 1, 2, 3]
 *            [1, 2, 3, 4]
 *            [2, 1, 2, 3]
 *            [3, 2, 1, 2]  ->  answer 2 (delete 's' and 't', leaving
 *            "ea" on both sides).
 */
class Solution
{
public:
    int minDistance(std::string word1, std::string word2)
    {
        size_t n = word1.size(), m = word2.size();
        std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));

        // base cases: delete everything against an empty prefix
        for (size_t i = 0; i <= n; ++i)
            dp[i][0] = (int)i;
        for (size_t j = 0; j <= m; ++j)
            dp[0][j] = (int)j;

        for (size_t i = 1; i <= n; ++i)
        {
            for (size_t j = 1; j <= m; ++j)
            {
                if (word1[i - 1] == word2[j - 1])
                    dp[i][j] = dp[i - 1][j - 1];
                else
                    dp[i][j] = 1 + std::min(dp[i - 1][j], dp[i][j - 1]);
            }
        }

        return dp[n][m];
    }
};
