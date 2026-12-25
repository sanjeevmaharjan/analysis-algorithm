/**
 * @file longest_palindromic_subsequence.cpp
 * @brief LeetCode 516: Longest Palindromic Subsequence.
 *
 * Problem: Longest Palindromic Subsequence
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/longest-palindromic-subsequence/
 *
 * Given a string s, find the longest palindromic subsequence's length in s.
 *
 * A subsequence is a sequence that can be derived from another sequence by deleting some or no elements without changing the order of the remaining elements.
 *
 *  
 *
 * Example 1:
 *
 * Input: s = "bbbab"
 * Output: 4
 * Explanation: One possible longest palindromic subsequence is "bbbb".
 *
 * Example 2:
 *
 * Input: s = "cbbd"
 * Output: 2
 * Explanation: One possible longest palindromic subsequence is "bb".
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= s.length <= 1000
 *
 * - s consists only of lowercase English letters.
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * State:     dp[i,j] = length of the longest palindromic subsequence
 *            inside s[i..j] (1-based, s[1..n]).
 * Recurrence: if s[i] == s[j]: dp[i,j] = dp[i+1,j-1] + 2
 *               - take both ends as the outer pair of the palindrome.
 *             else: dp[i,j] = max(dp[i+1,j], dp[i,j-1])
 *               - the ends cannot both be used, so drop one of them.
 *             Fill by increasing length so every shorter interval
 *             is known when dp[i,j] is computed.
 * Base case: dp[i,i] = 1 - a single character is a palindrome of
 *            length 1; an empty interval (i > j) contributes 0.
 * Answer:    dp[1,n] - the whole string.
 *
 * Example: s = "bbbab"
 *          length 1: [1, 1, 1, 1, 1]
 *          length 2: [2, 2, 1, 1]
 *          length 3: [3, 2, 3]
 *          length 4: [3, 3]
 *          length 5: dp[1,5] = dp[2,4] + 2 = 2 + 2 = 4 ("bbbb").
 */
class Solution
{
public:
    int longestPalindromeSubseq(std::string s)
    {
        int n = s.size();
        if (n == 0)
            return 0;

        std::vector<std::vector<int>> dp(n, std::vector<int>(n, 0));

        // base case: single characters
        for (int i = 0; i < n; ++i)
        {
            dp[i][i] = 1;
        }

        // fill by increasing length
        for (int len = 2; len <= n; ++len)
        {
            for (int i = 0; i + len - 1 < n; ++i)
            {
                int j = i + len - 1;
                if (s[i] == s[j])
                {
                    // inside is empty when len == 2
                    dp[i][j] = (len == 2 ? 0 : dp[i + 1][j - 1]) + 2;
                }
                else
                {
                    dp[i][j] = std::max(dp[i + 1][j], dp[i][j - 1]);
                }
            }
        }

        return dp[0][n - 1];
    }
};
