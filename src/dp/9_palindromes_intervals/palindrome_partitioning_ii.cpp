/**
 * @file palindrome_partitioning_ii.cpp
 * @brief LeetCode 132: Palindrome Partitioning II.
 *
 * Problem: Palindrome Partitioning II
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/palindrome-partitioning-ii/
 *
 * Given a string s, partition s such that every substring of the partition is a palindrome. Return all possible palindrome partitioning of s.
 *
 *  
 *
 * Example 1:
 *
 * Input: s = "aab"
 * Output: [["a","a","b"],["aa","b"]]
 *
 * Example 2:
 *
 * Input: s = "a"
 * Output: [["a"]]
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= s.length <= 16
 *
 * - s contains only lowercase English letters.
 */

#include <string>
#include <vector>
#include <algorithm>
#include <limits.h>

/**
 * State:     dp[i] = minimum cuts to partition prefix s[1..i] into
 *            palindromes (1-based, s[1..n]). Also precompute
 *            pal[i,j] = whether s[i..j] is a palindrome.
 * Recurrence: pal[i,j] = (s[i] == s[j]) and (j - i < 2 or pal[i+1,j-1]),
 *             filled by increasing length.
 *             dp[i] = min over j <= i with pal[j,i] true of dp[j-1] + 1
 *             - the last piece is the palindrome s[j..i], cut after
 *             position j-1, and the prefix before it is optimal.
 * Base case: pal[i,i] = true; dp[0] = -1, so a whole-prefix palindrome
 *            gives dp[j-1] + 1 = 0 cuts when j = 1.
 * Answer:    dp[n] - the whole string.
 *
 * Example: s = "aab"
 *          pal true intervals: [1,1], [2,2], [3,3], [1,2] ("aa")
 *          dp[0] = -1
 *          dp[1] = dp[0] + 1 = 0          (last piece "a")
 *          dp[2] = dp[0] + 1 = 0          (last piece "aa")
 *          dp[3] = dp[2] + 1 = 1          (last piece "b")
 *          -> answer 1 ("aa" | "b").
 */
class Solution
{
public:
    int minCut(std::string s)
    {
        int n = s.size();
        if (n == 0)
            return 0;

        // pal[i][j]: is s[i..j] a palindrome? Fill by increasing length.
        std::vector<std::vector<bool>> pal(n, std::vector<bool>(n, false));
        for (int i = 0; i < n; ++i)
        {
            pal[i][i] = true;
        }
        for (int len = 2; len <= n; ++len)
        {
            for (int i = 0; i + len - 1 < n; ++i)
            {
                int j = i + len - 1;
                pal[i][j] = (s[i] == s[j]) && (len <= 3 || pal[i + 1][j - 1]);
            }
        }

        // dp[i]: min cuts for prefix of length i (s[0..i-1] in code).
        std::vector<int> dp(n + 1, INT_MAX);
        dp[0] = -1;
        for (int i = 1; i <= n; ++i)
        {
            for (int j = 1; j <= i; ++j)
            {
                // last piece s[j..i] (1-based) = s[j-1..i-1] in code
                if (pal[j - 1][i - 1])
                {
                    dp[i] = std::min(dp[i], dp[j - 1] + 1);
                }
            }
        }

        return dp[n];
    }
};
