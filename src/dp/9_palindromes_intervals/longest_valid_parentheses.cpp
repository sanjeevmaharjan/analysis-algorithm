/**
 * @file longest_valid_parentheses.cpp
 * @brief LeetCode 32: Longest Valid Parentheses.
 *
 * Problem: Longest Valid Parentheses
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/longest-valid-parentheses/
 *
 * Given a string containing just the characters '(' and ')', return the length of the longest valid (well-formed) parentheses substring.
 *
 *  
 *
 * Example 1:
 *
 * Input: s = "(()"
 * Output: 2
 * Explanation: The longest valid parentheses substring is "()".
 *
 * Example 2:
 *
 * Input: s = ")()())"
 * Output: 4
 * Explanation: The longest valid parentheses substring is "()()".
 *
 * Example 3:
 *
 * Input: s = ""
 * Output: 0
 *
 *  
 *
 * Constraints:
 *
 * - 0 <= s.length <= 3 * 104
 *
 * - s[i] is '(', or ')'.
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * State:     dp[i] = length of the longest valid (well-formed)
 *            parentheses substring ending exactly at position i
 *            (1-based, s[1..n]).
 * Recurrence: only s[i] = ')' can end a valid substring.
 *             - If s[i-1] = '(': the pair "()" closes here, so
 *               dp[i] = dp[i-2] + 2 (extend whatever ended before it).
 *             - Else s[i-1] = ')' and the valid block ending at i-1
 *               has length dp[i-1]; its matching '(' would sit at
 *               position i - dp[i-1] - 1. If that is '(' then
 *               dp[i] = dp[i-1] + 2 + dp[i - dp[i-1] - 2]
 *               (the block, this new pair around it, and any valid
 *               substring ending just before the matched '(').
 *             Otherwise dp[i] = 0. Fill left to right.
 * Base case: dp[0] = 0 (empty prefix) and dp[i] = 0 wherever
 *            s[i] = '(' - no valid substring ends with '('.
 * Answer:    max(dp[1], ..., dp[n]) - it can end anywhere.
 *
 * Example: s = ")()())"
 *          dp = [0, 0, 2, 0, 4, 0]
 *          (dp[3] = dp[1] + 2 = 2; dp[5] = dp[3] + 2 = 4;
 *           at i = 6 the would-be match s[1] = ')' fails, so 0)
 *          -> answer 4 ("()()").
 */
class Solution
{
public:
    int longestValidParentheses(std::string s)
    {
        int n = s.size();
        std::vector<int> dp(n, 0);

        int best = 0;
        for (int i = 1; i < n; ++i)
        {
            if (s[i] != ')')
                continue;

            if (s[i - 1] == '(')
            {
                // "()" pair ending at i, extend the block before it
                dp[i] = (i >= 2 ? dp[i - 2] : 0) + 2;
            }
            else
            {
                // s[i-1] == ')': match s[i] with the '(' just before
                // the valid block ending at i-1, if there is one
                int match = i - dp[i - 1] - 1;
                if (match >= 0 && s[match] == '(')
                {
                    dp[i] = dp[i - 1] + 2 + (match >= 1 ? dp[match - 1] : 0);
                }
            }

            best = std::max(best, dp[i]);
        }

        return best;
    }
};
