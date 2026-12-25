/**
 * @file regular_expression_matching.cpp
 * @brief LeetCode 10: Regular Expression Matching.
 *
 * Problem: Regular Expression Matching
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/regular-expression-matching/
 *
 * Given an input string s and a pattern p, implement regular expression matching with support for '.' and '*' where:
 *
 * - '.' Matches any single character.​​​​
 *
 * - '*' Matches zero or more of the preceding element.
 *
 * Return a boolean indicating whether the matching covers the entire input string (not partial).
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
 * Input: s = "aa", p = "a*"
 * Output: true
 * Explanation: '*' means zero or more of the preceding element, 'a'. Therefore, by repeating 'a' once, it becomes "aa".
 *
 * Example 3:
 *
 * Input: s = "ab", p = ".*"
 * Output: true
 * Explanation: ".*" means "zero or more (*) of any character (.)".
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= s.length <= 20
 *
 * - 1 <= p.length <= 20
 *
 * - s contains only lowercase English letters.
 *
 * - p contains only lowercase English letters, '.', and '*'.
 *
 * - It is guaranteed for each appearance of the character '*', there will be a previous valid character to match.
 */

#include <string>
#include <vector>

/**
 * State:     dp[i,j] = true if s[1..i] matches the pattern p[1..j]
 *            (1-based), where '.' matches any single character and
 *            "x*" matches zero or more of the preceding element x.
 * Recurrence: look at the last pattern character p[j]:
 *            - '*': it applies to p[j-1], giving two options.
 *              Use it zero times, dropping "p[j-1]*" entirely:
 *              dp[i,j-2]. Or, if p[j-1] matches s[i] (equal or '.'),
 *              let it consume s[i] and stay available: dp[i-1,j].
 *              dp[i,j] = dp[i,j-2] or (matches(s[i], p[j-1]) and
 *              dp[i-1,j]).
 *            - '.' or p[j] == s[i]: consume both last characters:
 *              dp[i,j] = dp[i-1,j-1].
 *            - otherwise dp[i,j] = false.
 * Base case: dp[0,0] = true (empty matches empty). dp[0,j] can only
 *            become true by zeroing out "x*" pairs: if p[j] == '*'
 *            then dp[0,j] = dp[0,j-2]. dp[i,0] = false for i > 0.
 * Answer:    dp[n,m] for the full string and pattern.
 *
 * Example: s = "aab", p = "c*a*b"
 *          dp =
 *            [1, 0, 1, 0, 1, 0]
 *            [0, 0, 0, 1, 1, 0]
 *            [0, 0, 0, 0, 1, 0]
 *            [0, 0, 0, 0, 0, 1]  ->  answer true ("c*" used zero
 *            times, "a*" takes "aa", 'b' matches).
 */
class Solution
{
public:
    bool isMatch(std::string s, std::string p)
    {
        size_t n = s.size(), m = p.size();
        std::vector<std::vector<char>> dp(n + 1, std::vector<char>(m + 1, 0));
        dp[0][0] = 1;

        // base case: empty s matches only by zeroing out "x*" pairs
        for (size_t j = 2; j <= m; ++j)
        {
            if (p[j - 1] == '*')
                dp[0][j] = dp[0][j - 2];
        }

        for (size_t i = 1; i <= n; ++i)
        {
            for (size_t j = 1; j <= m; ++j)
            {
                if (p[j - 1] == '*')
                {
                    // zero uses of p[j-1], or one more use eating s[i]
                    dp[i][j] = dp[i][j - 2] ||
                               ((p[j - 2] == '.' || p[j - 2] == s[i - 1]) &&
                                dp[i - 1][j]);
                }
                else if (p[j - 1] == '.' || p[j - 1] == s[i - 1])
                {
                    dp[i][j] = dp[i - 1][j - 1];
                }
            }
        }

        return dp[n][m];
    }
};
