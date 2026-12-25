/**
 * @file wildcard_matching.cpp
 * @brief LeetCode 44: Wildcard Matching.
 *
 * Problem: Wildcard Matching
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/wildcard-matching/
 *
 * Given an input string (s) and a pattern (p), implement wildcard pattern matching with support for '?' and '*' where:
 *
 * - '?' Matches any single character.
 *
 * - '*' Matches any sequence of characters (including the empty sequence).
 *
 * The matching should cover the entire input string (not partial).
 *
 *  
 *
 * Example 1:
 *
 * Input: s = "aa", p = "a"
 * Output: false
 * Explanation: "a" does not match the entire string "aa".
 *
 * Example 2:
 *
 * Input: s = "aa", p = "*"
 * Output: true
 * Explanation: '*' matches any sequence.
 *
 * Example 3:
 *
 * Input: s = "cb", p = "?a"
 * Output: false
 * Explanation: '?' matches 'c', but the second letter is 'a', which does not match 'b'.
 *
 *  
 *
 * Constraints:
 *
 * - 0 <= s.length, p.length <= 2000
 *
 * - s contains only lowercase English letters.
 *
 * - p contains only lowercase English letters, '?' or '*'.
 */

#include <string>
#include <vector>

/**
 * State:     dp[i,j] = true if s[1..i] matches the pattern p[1..j]
 *            (1-based), where '?' matches any single character and
 *            '*' matches any sequence, including empty.
 * Recurrence: look at the last pattern character p[j]:
 *            - '*': either it matches nothing, dp[i,j-1], or it
 *              swallows s[i] and stays available, dp[i-1,j]:
 *              dp[i,j] = dp[i,j-1] or dp[i-1,j].
 *            - '?' or p[j] == s[i]: both last characters are
 *              consumed together: dp[i,j] = dp[i-1,j-1].
 *            - otherwise dp[i,j] = false.
 * Base case: dp[0,0] = true (empty matches empty). dp[0,j] is true
 *            only while p[1..j] is all '*'s, each matching empty;
 *            dp[i,0] = false for i > 0.
 * Answer:    dp[n,m] for the full string and pattern.
 *
 * Example: s = "adceb", p = "*a*b"
 *          dp =
 *            [1, 1, 0, 0, 0]
 *            [0, 1, 1, 1, 0]
 *            [0, 1, 0, 1, 0]
 *            [0, 1, 0, 1, 0]
 *            [0, 1, 0, 1, 0]
 *            [0, 1, 0, 1, 1]  ->  answer true (first '*' takes "",
 *            'a' matches, second '*' takes "dce", 'b' matches).
 */
class Solution
{
public:
    bool isMatch(std::string s, std::string p)
    {
        size_t n = s.size(), m = p.size();
        std::vector<std::vector<char>> dp(n + 1, std::vector<char>(m + 1, 0));
        dp[0][0] = 1;

        // base case: empty s matches only a run of '*'s
        for (size_t j = 1; j <= m; ++j)
        {
            if (p[j - 1] == '*')
                dp[0][j] = dp[0][j - 1];
        }

        for (size_t i = 1; i <= n; ++i)
        {
            for (size_t j = 1; j <= m; ++j)
            {
                if (p[j - 1] == '*')
                    // '*' matches empty, or swallows s[i] and stays
                    dp[i][j] = dp[i][j - 1] || dp[i - 1][j];
                else if (p[j - 1] == '?' || p[j - 1] == s[i - 1])
                    dp[i][j] = dp[i - 1][j - 1];
            }
        }

        return dp[n][m];
    }
};
