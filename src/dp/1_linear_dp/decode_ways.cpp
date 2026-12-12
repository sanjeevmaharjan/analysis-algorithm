/**
 * @file decode_ways.cpp
 * @brief LeetCode 91: Decode Ways.
 *
 * Problem: Decode Ways
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/decode-ways/
 *
 * You have intercepted a secret message encoded as a string of numbers. The message is decoded via the following mapping:
 *
 * "1" -> 'A'
 *
 * "2" -> 'B'
 *
 * ...
 *
 * "25" -> 'Y'
 *
 * "26" -> 'Z'
 *
 * However, while decoding the message, you realize that there are many different ways you can decode the message because some codes are contained in other codes ("2" and "5" vs "25").
 *
 * For example, "11106" can be decoded into:
 *
 * - "AAJF" with the grouping (1, 1, 10, 6)
 *
 * - "KJF" with the grouping (11, 10, 6)
 *
 * - The grouping (1, 11, 06) is invalid because "06" is not a valid code (only "6" is valid).
 *
 * Note: there may be strings that are impossible to decode.
 *
 * Given a string s containing only digits, return the number of ways to decode it. If the entire string cannot be decoded in any valid way, return 0.
 *
 * The test cases are generated so that the answer fits in a 32-bit integer.
 *
 *  
 *
 * Example 1:
 *
 * Input: s = "12"
 *
 * Output: 2
 *
 * Explanation:
 *
 * "12" could be decoded as "AB" (1 2) or "L" (12).
 *
 * Example 2:
 *
 * Input: s = "226"
 *
 * Output: 3
 *
 * Explanation:
 *
 * "226" could be decoded as "BZ" (2 26), "VF" (22 6), or "BBF" (2 2 6).
 *
 * Example 3:
 *
 * Input: s = "06"
 *
 * Output: 0
 *
 * Explanation:
 *
 * "06" cannot be mapped to "F" because of the leading zero ("6" is different from "06"). In this case, the string is not a valid encoding, so return 0.
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= s.length <= 100
 *
 * - s contains only digits and may contain leading zero(s).
 */

#include <string>
#include <vector>

/**
 * At i-th step:
 *
 * Alone Possible:
 *  [i-1] + 1 (i-th char). Ways = dp[i-1]
 * Else: 0
 *
 * Together possible:
 *  [i-2] + 1 (i-1, i-th). Ways = dp[i-2]
 * Else: 0
 *
 * Choice is either (alone or 0) plus (together or 0).
 * So. dp[i] = (isAloneValid ? dp[i-1]: 0) + (isTogetherValid ? dp[i-2]: 0)
 *
 * Base case:
 *
 * dp[0] = isAloneValid ? 1 : 0    (Take the character singly - if possible)
 * dp[1] = (isAloneValid ? dp[0] : 0) + (isTogetherValid ? 1 : 0)    (Take the character singly or with 0-th char)
 *
 */
class Solution
{
public:
    int numDecodings(std::string s)
    {
        size_t n = s.size();

        auto digitize = [](char c)
        { return c - '0'; };

        auto isAloneValid = [](char c)
        { return c != '0'; };   // 0 cannot be taken. Only 1-9 are valid values.

        auto isTogetherValid = [&digitize](char c, char prevC)
        {
            int num = digitize(prevC) * 10 + digitize(c);
            return prevC != '0' && num < 27;    // cannot be '0x' or greater than 26
        };

        // base cases
        int minus2 = isAloneValid(s[0]) ? 1 : 0;
        if (n == 1)
            return minus2;
        int minus1 = (isAloneValid(s[1]) ? minus2 : 0) + (isTogetherValid(s[1], s[0]) ? 1 : 0);
        if (n == 2)
            return minus1;

        // Initial case is: dp[2] = (IAV ? dp[1] : 0) + (ITV ? dp[0] : 0);
        int ith;
        for (int i = 2; i < n; ++i, minus2 = minus1, minus1 = ith)
        {
            ith = (isAloneValid(s[i]) ? minus1 : 0) + (isTogetherValid(s[i], s[i - 1]) ? minus2 : 0);
        }

        return ith;
    }
};
