/**
 * @file distinct_subsequences.cpp
 * @brief LeetCode 115: Distinct Subsequences.
 *
 * Problem: Distinct Subsequences
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/distinct-subsequences/
 *
 * Given two strings s and t, return the number of distinct subsequences of s which equals t.
 *
 * The test cases are generated so that the answer fits on a 32-bit signed integer.
 *
 *  
 *
 * Example 1:
 *
 * Input: s = "rabbbit", t = "rabbit"
 * Output: 3
 * Explanation:
 * As shown below, there are 3 ways you can generate "rabbit" from s.
 * rabbbit
 * rabbbit
 * rabbbit
 *
 * Example 2:
 *
 * Input: s = "babgbag", t = "bag"
 * Output: 5
 * Explanation:
 * As shown below, there are 5 ways you can generate "bag" from s.
 * babgbag
 * babgbag
 * babgbag
 * babgbag
 * babgbag
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= s.length, t.length <= 1000
 *
 * - s and t consist of English letters.
 */

#include <string>
#include <vector>
#include <algorithm>
#include <limits.h>

/**
 * State:     dp[i,j] = number of distinct subsequences of s[1..i] that
 *            equal t[1..j] (1-based).
 * Recurrence: always an option to skip s[i]: dp[i-1,j] ways.
 *            If s[i] == t[j], s[i] can also serve as the last
 *            character of t, adding dp[i-1,j-1] more ways:
 *            dp[i,j] = dp[i-1,j] + (s[i] == t[j] ? dp[i-1,j-1] : 0).
 * Base case: dp[i,0] = 1 for all i - the empty t is formed exactly
 *            once, by taking nothing. dp[0,j] = 0 for j > 0 - a
 *            nonempty t cannot come from an empty s.
 * Answer:    dp[n,m]. Counts are kept in long long and capped above
 *            INT_MAX: intermediate cells can overflow 32 bits even
 *            when the final answer fits, and capping is safe because
 *            all terms are non-negative, so any cell that feeds the
 *            answer with a capped value would push it past INT_MAX.
 *
 * Example: s = "babgbag", t = "bag"
 *          dp =
 *            [1, 0, 0, 0]
 *            [1, 1, 0, 0]
 *            [1, 1, 1, 0]
 *            [1, 2, 1, 0]
 *            [1, 2, 1, 1]
 *            [1, 3, 1, 1]
 *            [1, 3, 4, 1]
 *            [1, 3, 4, 5]  ->  answer 5.
 */
class Solution
{
public:
    int numDistinct(std::string s, std::string t)
    {
        size_t n = s.size(), m = t.size();
        const long long CAP = (long long)INT_MAX + 1;
        std::vector<std::vector<long long>> dp(n + 1, std::vector<long long>(m + 1, 0));

        // base case: empty t is formed exactly once
        for (size_t i = 0; i <= n; ++i)
            dp[i][0] = 1;

        for (size_t i = 1; i <= n; ++i)
        {
            for (size_t j = 1; j <= m; ++j)
            {
                dp[i][j] = dp[i - 1][j]; // skip s[i]
                if (s[i - 1] == t[j - 1])
                    dp[i][j] = std::min(CAP, dp[i][j] + dp[i - 1][j - 1]);
            }
        }

        return (int)dp[n][m];
    }
};
