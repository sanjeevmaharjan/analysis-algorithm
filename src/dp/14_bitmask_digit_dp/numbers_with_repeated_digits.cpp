/**
 * @file numbers_with_repeated_digits.cpp
 * @brief LeetCode 1012: Numbers With Repeated Digits.
 *
 * Problem: Numbers With Repeated Digits
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/numbers-with-repeated-digits/
 *
 * Given an integer n, return the number of positive integers in the range [1, n] that have at least one repeated digit.
 *
 *  
 *
 * Example 1:
 *
 * Input: n = 20
 * Output: 1
 * Explanation: The only positive number (<= 20) with at least 1 repeated digit is 11.
 *
 * Example 2:
 *
 * Input: n = 100
 * Output: 10
 * Explanation: The positive numbers (<= 100) with atleast 1 repeated digit are 11, 22, 33, 44, 55, 66, 77, 88, 99, and 100.
 *
 * Example 3:
 *
 * Input: n = 1000
 * Output: 262
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= n <= 109
 */

#include <string>
#include <vector>
#include <cstring>

/**
 * State:     dp[pos][mask][tight][started] = number of completions of
 *            the suffix starting at position pos of n's decimal string
 *            that keep all digits distinct, where mask has bit d set
 *            for each digit d already used. tight = 1 means the prefix
 *            equals n's prefix so far, so this digit is capped by n's
 *            digit; tight = 0 means the prefix is already smaller.
 *            started = 1 means a non-leading-zero digit was placed;
 *            leading zeros are not put in mask, so 101 still counts
 *            the 0 as a real digit once the number has started.
 * Recurrence: if not started, skipping this position (leading zero,
 *            mask unchanged) is one option; besides that, try every
 *            digit d <= limit that is not already in mask (and d > 0
 *            when not started, since that case is the skip) and add
 *            dp[pos+1][mask | bit(d)][tight && d == limit][1].
 * Base case: pos == length: count 1 if started (a positive integer
 *            with all distinct digits), else 0.
 * Answer:    n - dp[0][0][1][0]: every positive integer up to n either
 *            has all distinct digits or has a repeated digit.
 *            Only tight = 0 states are memoized.
 *
 * Example: n = 20
 *          distinct-digit numbers: 1..9 (9 of them) and
 *          10, 12, 13, 14, 15, 16, 17, 18, 19, 20 (10 of them) = 19
 *          answer = 20 - 19 = 1  (only 11 has a repeated digit)
 */
class Solution
{
public:
    int numDupDigitsAtMostN(int n)
    {
        std::string s = std::to_string(n);
        std::memset(memo, -1, sizeof(memo));
        long long distinct = solve(s, 0, 0, true, false);
        return (int)(n - distinct);
    }

private:
    long long memo[11][1 << 10][2]; // memo[pos][mask][started], tight = false

    long long solve(const std::string &s, int pos, int mask,
                    bool tight, bool started)
    {
        if (pos == (int)s.size())
            return started ? 1 : 0;

        if (!tight && memo[pos][mask][started] != -1)
            return memo[pos][mask][started];

        long long total = 0;
        if (!started)
            total += solve(s, pos + 1, mask, false, false); // leading zero

        int limit = tight ? s[pos] - '0' : 9;
        for (int d = started ? 0 : 1; d <= limit; ++d)
        {
            if (mask & (1 << d))
                continue; // digit already used - would repeat
            total += solve(s, pos + 1, mask | (1 << d),
                           tight && d == limit, true);
        }

        if (!tight)
            memo[pos][mask][started] = total;
        return total;
    }
};
