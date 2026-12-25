/**
 * @file minimum_insertion_steps_to_make_a_string_palindrome.cpp
 * @brief LeetCode 1312: Minimum Insertion Steps to Make a String Palindrome.
 *
 * Problem: Minimum Insertion Steps to Make a String Palindrome
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/minimum-insertion-steps-to-make-a-string-palindrome/
 *
 * Given a string s. In one step you can insert any character at any index of the string.
 *
 * Return the minimum number of steps to make s palindrome.
 *
 * A Palindrome String is one that reads the same backward as well as forward.
 *
 *  
 *
 * Example 1:
 *
 * Input: s = "zzazz"
 * Output: 0
 * Explanation: The string "zzazz" is already palindrome we do not need any insertions.
 *
 * Example 2:
 *
 * Input: s = "mbadm"
 * Output: 2
 * Explanation: String can be "mbdadbm" or "mdbabdm".
 *
 * Example 3:
 *
 * Input: s = "leetcode"
 * Output: 5
 * Explanation: Inserting 5 characters the string becomes "leetcodocteel".
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= s.length <= 500
 *
 * - s consists of lowercase English letters.
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * State:     dp[i,j] = minimum insertions needed to make s[i..j]
 *            a palindrome (1-based, s[1..n]).
 * Recurrence: if s[i] == s[j]: dp[i,j] = dp[i+1,j-1]
 *               - matching ends pair up for free; fix the inside.
 *             else: dp[i,j] = 1 + min(dp[i+1,j], dp[i,j-1])
 *               - insert a copy of one end next to the other end
 *               (cost 1), then fix the remaining interval.
 *             Fill by increasing length so every shorter interval
 *             is known when dp[i,j] is computed.
 * Base case: dp[i,i] = 0 - a single character is already a
 *            palindrome; an empty interval (i > j) needs 0.
 * Answer:    dp[1,n] - the whole string.
 *
 * Example: s = "mbadm"
 *          length 1: [0, 0, 0, 0, 0]
 *          length 2: [1, 1, 1, 1]
 *          length 3: [2, 2, 2]
 *          length 4: [3, 3]
 *          length 5: dp[1,5] = dp[2,4] = 2 (s[1] == s[5] == 'm').
 */
class Solution
{
public:
    int minInsertions(std::string s)
    {
        int n = s.size();
        if (n == 0)
            return 0;

        std::vector<std::vector<int>> dp(n, std::vector<int>(n, 0));

        // base case dp[i][i] = 0 already set; fill by increasing length
        for (int len = 2; len <= n; ++len)
        {
            for (int i = 0; i + len - 1 < n; ++i)
            {
                int j = i + len - 1;
                if (s[i] == s[j])
                {
                    // inside is empty when len == 2
                    dp[i][j] = (len == 2 ? 0 : dp[i + 1][j - 1]);
                }
                else
                {
                    dp[i][j] = 1 + std::min(dp[i + 1][j], dp[i][j - 1]);
                }
            }
        }

        return dp[0][n - 1];
    }
};
