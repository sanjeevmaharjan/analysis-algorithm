/**
 * @file interleaving_string.cpp
 * @brief LeetCode 97: Interleaving String.
 *
 * Problem: Interleaving String
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/interleaving-string/
 *
 * Given strings s1, s2, and s3, find whether s3 is formed by an interleaving of s1 and s2.
 *
 * An interleaving of two strings s and t is a configuration where s and t are divided into n and m substrings respectively, such that:
 *
 * - s = s1 + s2 + ... + sn
 *
 * - t = t1 + t2 + ... + tm
 *
 * - |n - m| <= 1
 *
 * - The interleaving is s1 + t1 + s2 + t2 + s3 + t3 + ... or t1 + s1 + t2 + s2 + t3 + s3 + ...
 *
 * Note: a + b is the concatenation of strings a and b.
 *
 *  
 *
 * Example 1:
 *
 * Input: s1 = "aabcc", s2 = "dbbca", s3 = "aadbbcbcac"
 * Output: true
 * Explanation: One way to obtain s3 is:
 * Split s1 into s1 = "aa" + "bc" + "c", and s2 into s2 = "dbbc" + "a".
 * Interleaving the two splits, we get "aa" + "dbbc" + "bc" + "a" + "c" = "aadbbcbcac".
 * Since s3 can be obtained by interleaving s1 and s2, we return true.
 *
 * Example 2:
 *
 * Input: s1 = "aabcc", s2 = "dbbca", s3 = "aadbbbaccc"
 * Output: false
 * Explanation: Notice how it is impossible to interleave s2 with any other string to obtain s3.
 *
 * Example 3:
 *
 * Input: s1 = "", s2 = "", s3 = ""
 * Output: true
 *
 *  
 *
 * Constraints:
 *
 * - 0 <= s1.length, s2.length <= 100
 *
 * - 0 <= s3.length <= 200
 *
 * - s1, s2, and s3 consist of lowercase English letters.
 *
 *  
 *
 * Follow up: Could you solve it using only O(s2.length) additional memory space?
 */

#include <string>
#include <vector>

/**
 * State:     dp[i,j] = true if the first i+j characters of s3 can be
 *            formed by interleaving s1[1..i] and s2[1..j] (1-based),
 *            keeping each string's internal order.
 * Recurrence: the last character taken is s3[i+j], and it came from
 *            one of the two strings:
 *            dp[i,j] = (dp[i-1,j] and s1[i] == s3[i+j])   // from s1
 *                   or (dp[i,j-1] and s2[j] == s3[i+j])   // from s2
 * Base case: dp[0,0] = true (empty + empty = empty). The first row
 *            and column follow the recurrence with only one string
 *            available: dp[i,0] needs s1[1..i] == s3[1..i], and
 *            dp[0,j] needs s2[1..j] == s3[1..j].
 * Answer:    dp[n,m], and only possible when n + m == |s3|.
 *
 * Example: s1 = "aab", s2 = "axy", s3 = "aaxaby"
 *          dp =
 *            [1, 1, 0, 0]
 *            [1, 1, 1, 0]
 *            [1, 0, 1, 0]
 *            [0, 0, 1, 1]  ->  answer true (a from s1, a x from s2,
 *            a b from s1, y from s2).
 */
class Solution
{
public:
    bool isInterleave(std::string s1, std::string s2, std::string s3)
    {
        size_t n = s1.size(), m = s2.size();
        if (n + m != s3.size())
            return false;

        std::vector<std::vector<char>> dp(n + 1, std::vector<char>(m + 1, 0));
        dp[0][0] = 1;

        // first column: only s1 contributes
        for (size_t i = 1; i <= n; ++i)
            dp[i][0] = dp[i - 1][0] && s1[i - 1] == s3[i - 1];
        // first row: only s2 contributes
        for (size_t j = 1; j <= m; ++j)
            dp[0][j] = dp[0][j - 1] && s2[j - 1] == s3[j - 1];

        for (size_t i = 1; i <= n; ++i)
        {
            for (size_t j = 1; j <= m; ++j)
            {
                dp[i][j] = (dp[i - 1][j] && s1[i - 1] == s3[i + j - 1]) ||
                           (dp[i][j - 1] && s2[j - 1] == s3[i + j - 1]);
            }
        }

        return dp[n][m];
    }
};
