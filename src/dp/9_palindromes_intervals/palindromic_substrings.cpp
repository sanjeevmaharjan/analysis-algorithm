/**
 * @file palindromic_substrings.cpp
 * @brief LeetCode 647: Palindromic Substrings.
 *
 * Problem: Palindromic Substrings
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/palindromic-substrings/
 *
 * Given a string s, return the number of palindromic substrings in it.
 *
 * A string is a palindrome when it reads the same backward as forward.
 *
 * A substring is a contiguous sequence of characters within the string.
 *
 *  
 *
 * Example 1:
 *
 * Input: s = "abc"
 * Output: 3
 * Explanation: Three palindromic strings: "a", "b", "c".
 *
 * Example 2:
 *
 * Input: s = "aaa"
 * Output: 6
 * Explanation: Six palindromic strings: "a", "a", "a", "aa", "aa", "aaa".
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= s.length <= 1000
 *
 * - s consists of lowercase English letters.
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
 * Answer:    count of all [i,j] with dp[i,j] true - each palindromic
 *            substring is counted once, at its own interval.
 *
 * Example: s = "aaa"
 *          length 1: dp[1,1], dp[2,2], dp[3,3] true   -> 3
 *          length 2: dp[1,2], dp[2,3] true            -> 2
 *          length 3: dp[1,3] true                     -> 1
 *          -> answer 3 + 2 + 1 = 6.
 */
class Solution
{
public:
    int countSubstrings(std::string s)
    {
        int n = s.size();
        std::vector<std::vector<bool>> dp(n, std::vector<bool>(n, false));

        int count = 0;

        // base case: single characters
        for (int i = 0; i < n; ++i)
        {
            dp[i][i] = true;
            ++count;
        }

        // fill by increasing length
        for (int len = 2; len <= n; ++len)
        {
            for (int i = 0; i + len - 1 < n; ++i)
            {
                int j = i + len - 1;
                dp[i][j] = (s[i] == s[j]) && (len <= 3 || dp[i + 1][j - 1]);

                if (dp[i][j])
                    ++count;
            }
        }

        return count;
    }
};
