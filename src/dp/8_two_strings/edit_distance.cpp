/**
 * @file edit_distance.cpp
 * @brief LeetCode 72: Edit Distance.
 *
 * Problem: Edit Distance
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/edit-distance/
 *
 * Given two strings word1 and word2, return the minimum number of operations required to convert word1 to word2.
 *
 * You have the following three operations permitted on a word:
 *
 * - Insert a character
 *
 * - Delete a character
 *
 * - Replace a character
 *
 *  
 *
 * Example 1:
 *
 * Input: word1 = "horse", word2 = "ros"
 * Output: 3
 * Explanation:
 * horse -> rorse (replace 'h' with 'r')
 * rorse -> rose (remove 'r')
 * rose -> ros (remove 'e')
 *
 * Example 2:
 *
 * Input: word1 = "intention", word2 = "execution"
 * Output: 5
 * Explanation:
 * intention -> inention (remove 't')
 * inention -> enention (replace 'i' with 'e')
 * enention -> exention (replace 'n' with 'x')
 * exention -> exection (replace 'n' with 'c')
 * exection -> execution (insert 'u')
 *
 *  
 *
 * Constraints:
 *
 * - 0 <= word1.length, word2.length <= 500
 *
 * - word1 and word2 consist of lowercase English letters.
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * State:     dp[i,j] = minimum operations to convert the prefix
 *            word1[1..i] into word2[1..j] (1-based).
 * Recurrence: if word1[i] == word2[j], the last characters already
 *            match: dp[i,j] = dp[i-1,j-1].
 *            Otherwise pay 1 for the cheapest fix:
 *            dp[i,j] = 1 + min(dp[i-1,j-1],   // replace word1[i]
 *                              dp[i-1,j],     // delete word1[i]
 *                              dp[i,j-1])     // insert word2[j]
 * Base case: dp[i,0] = i (delete all i characters) and
 *            dp[0,j] = j (insert all j characters).
 * Answer:    dp[n,m] for the full strings.
 *
 * Example: word1 = "horse", word2 = "ros"
 *          dp =
 *            [0, 1, 2, 3]
 *            [1, 1, 2, 3]
 *            [2, 2, 1, 2]
 *            [3, 2, 2, 2]
 *            [4, 3, 3, 2]
 *            [5, 4, 4, 3]  ->  answer 3 (replace h->r, delete r,
 *            delete e).
 */
class Solution
{
public:
    int minDistance(std::string word1, std::string word2)
    {
        size_t n = word1.size(), m = word2.size();
        std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));

        // base cases: delete all / insert all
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
                    dp[i][j] = 1 + std::min({dp[i - 1][j - 1], // replace
                                             dp[i - 1][j],     // delete
                                             dp[i][j - 1]});   // insert
            }
        }

        return dp[n][m];
    }
};
