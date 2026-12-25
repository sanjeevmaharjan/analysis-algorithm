/**
 * @file shortest_common_supersequence.cpp
 * @brief LeetCode 1092: Shortest Common Supersequence.
 *
 * Problem: Shortest Common Supersequence
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/shortest-common-supersequence/
 *
 * Given two strings str1 and str2, return the shortest string that has both str1 and str2 as subsequences. If there are multiple valid strings, return any of them.
 *
 * A string s is a subsequence of string t if deleting some number of characters from t (possibly 0) results in the string s.
 *
 *  
 *
 * Example 1:
 *
 * Input: str1 = "abac", str2 = "cab"
 * Output: "cabac"
 * Explanation:
 * str1 = "abac" is a subsequence of "cabac" because we can delete the first "c".
 * str2 = "cab" is a subsequence of "cabac" because we can delete the last "ac".
 * The answer provided is the shortest such string that satisfies these properties.
 *
 * Example 2:
 *
 * Input: str1 = "aaaaaaaa", str2 = "aaaaaaaa"
 * Output: "aaaaaaaa"
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= str1.length, str2.length <= 1000
 *
 * - str1 and str2 consist of lowercase English letters.
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * State:     dp[i,j] = length of the longest common subsequence of the
 *            prefixes str1[1..i] and str2[1..j] (1-based). The shortest
 *            common supersequence has length n + m - dp[n,m]: merge
 *            the strings, sharing exactly the LCS characters.
 * Recurrence: if str1[i] == str2[j], take the shared character:
 *            dp[i,j] = dp[i-1,j-1] + 1.
 *            Otherwise drop one side:
 *            dp[i,j] = max(dp[i-1,j], dp[i,j-1]).
 * Base case: dp[0,j] = dp[i,0] = 0 - an empty prefix shares nothing.
 * Answer:    built by backtracking the table from (n, m) to (0, 0),
 *            collecting characters in reverse:
 *            - str1[i] == str2[j]: take it once, move diagonally.
 *            - else move toward the larger neighbour (up if
 *              dp[i-1,j] >= dp[i,j-1], else left) and take the
 *              character of the string being left behind - it is not
 *              shared, so the supersequence must contain it anyway.
 *            Leftover prefix characters are appended, then the whole
 *            collection is reversed.
 *
 * Example: str1 = "abac", str2 = "cab"
 *          dp (LCS lengths) =
 *            [0, 0, 0, 0]
 *            [0, 0, 1, 1]
 *            [0, 0, 1, 2]
 *            [0, 0, 1, 2]
 *            [0, 1, 1, 2]
 *          Backtrack from (4,3): 'c' and 'a' from str1 (moving up),
 *          'b' and 'a' shared (diagonal), leftover 'c' from str2.
 *          Collected "cabac", reversed -> "cabac" (length 4+3-2 = 5).
 */
class Solution
{
public:
    std::string shortestCommonSupersequence(std::string str1, std::string str2)
    {
        size_t n = str1.size(), m = str2.size();
        std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));

        for (size_t i = 1; i <= n; ++i)
        {
            for (size_t j = 1; j <= m; ++j)
            {
                if (str1[i - 1] == str2[j - 1])
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                else
                    dp[i][j] = std::max(dp[i - 1][j], dp[i][j - 1]);
            }
        }

        // backtrack, collecting the supersequence in reverse
        std::string reversed;
        size_t i = n, j = m;
        while (i > 0 && j > 0)
        {
            if (str1[i - 1] == str2[j - 1])
            {
                reversed += str1[i - 1]; // shared character, taken once
                --i;
                --j;
            }
            else if (dp[i - 1][j] >= dp[i][j - 1])
            {
                reversed += str1[i - 1]; // not shared, still needed
                --i;
            }
            else
            {
                reversed += str2[j - 1]; // not shared, still needed
                --j;
            }
        }
        while (i > 0)
            reversed += str1[--i];
        while (j > 0)
            reversed += str2[--j];

        std::reverse(reversed.begin(), reversed.end());
        return reversed;
    }
};
