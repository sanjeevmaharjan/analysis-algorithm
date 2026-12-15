/**
 * @file longest_palindromic_substring.cpp
 * @brief LeetCode 5: Longest Palindromic Substring.
 *
 * Problem: Longest Palindromic Substring
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/longest-palindromic-substring/
 *
 * Given a string s, return the longest palindromic substring in s.
 *
 *  
 *
 * Example 1:
 *
 * Input: s = "babad"
 * Output: "bab"
 * Explanation: "aba" is also a valid answer.
 *
 * Example 2:
 *
 * Input: s = "cbbd"
 * Output: "bb"
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= s.length <= 1000
 *
 * - s consist of only digits and English letters.
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * State:     dp[i,j] = whether substring s[i..j] is a palindrome
 *            (1-based, s[1..n]).
 * Recurrence: dp[i,j] = (s[i] == s[j]) and (j - i < 2 or dp[i+1,j-1])
 *            - the ends must match and the inside must already be a
 *            palindrome. Fill by increasing length so dp[i+1,j-1]
 *            (a shorter interval) is known when dp[i,j] is computed.
 * Base case: dp[i,i] = true - every single character is a palindrome;
 *            length-2 intervals need only s[i] == s[j].
 * Answer:    the longest [i,j] with dp[i,j] true; track its start
 *            and length while filling.
 *
 * Example: s = "babad"
 *          length 1: dp[1,1]..dp[5,5] all true
 *          length 3: dp[1,3] ("bab") and dp[2,4] ("aba") true,
 *                    dp[3,5] ("bad") false
 *          length 5: dp[1,5] false (s[1]='b' != s[5]='d')
 *          -> answer "bab" (first longest found).
 */
class Solution
{
public:
    std::string longestPalindrome(std::string s)
    {
        int n = s.size();
        if (n == 0)
            return "";

        std::vector<std::vector<bool>> dp(n, std::vector<bool>(n, false));

        int bestStart = 0;
        int bestLen = 1;

        // base case: single characters
        for (int i = 0; i < n; ++i)
        {
            dp[i][i] = true;
        }

        // fill by increasing length
        for (int len = 2; len <= n; ++len)
        {
            for (int i = 0; i + len - 1 < n; ++i)
            {
                int j = i + len - 1;
                dp[i][j] = (s[i] == s[j]) && (len <= 3 || dp[i + 1][j - 1]);

                if (dp[i][j] && len > bestLen)
                {
                    bestStart = i;
                    bestLen = len;
                }
            }
        }

        return s.substr(bestStart, bestLen);
    }
};
