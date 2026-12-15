/**
 * @file number_of_digit_one.cpp
 * @brief LeetCode 233: Number of Digit One.
 *
 * Problem: Number of Digit One
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/number-of-digit-one/
 *
 * Given an integer n, count the total number of digit 1 appearing in all non-negative integers less than or equal to n.
 *
 *  
 *
 * Example 1:
 *
 * Input: n = 13
 * Output: 6
 *
 * Example 2:
 *
 * Input: n = 0
 * Output: 0
 *
 *  
 *
 * Constraints:
 *
 * - 0 <= n <= 109
 */

#include <string>
#include <vector>
#include <cstring>

/**
 * State:     dp[pos][ones][tight] = total number of digit 1s written
 *            in all completions of the suffix starting at position pos
 *            of n's decimal string, given `ones` ones already placed
 *            in the prefix. tight = 1 means the prefix equals n's
 *            prefix so far, so this digit is capped by n's digit;
 *            tight = 0 means the prefix is already smaller and this
 *            digit is free (0..9). No started flag is needed: leading
 *            zeros are digit 0, never digit 1, so they add nothing.
 * Recurrence: try every allowed digit d at pos; each completion then
 *            contributes (ones + (d == 1)) ones from the prefix plus
 *            whatever the suffix adds, so sum over d of
 *            dp[pos+1][ones + (d == 1)][tight && d == limit].
 * Base case: pos == length: one complete number, contributing `ones`.
 * Answer:    dp[0][0][1] - count over all numbers from 0 to n.
 *            Only tight = 0 states are memoized (tight = 1 follows the
 *            single path along n's own digits).
 *
 * Example: n = 13
 *          numbers containing 1: 1, 10, 11, 12, 13
 *          ones per number:      1 + 1 + 2 + 1 + 1 = 6  ->  answer 6
 */
class Solution
{
public:
    int countDigitOne(int n)
    {
        std::string s = std::to_string(n);
        std::memset(memo, -1, sizeof(memo));
        return (int)solve(s, 0, 0, true);
    }

private:
    long long memo[11][11]; // memo[pos][ones] for tight = false

    long long solve(const std::string &s, int pos, int ones, bool tight)
    {
        if (pos == (int)s.size())
            return ones;

        if (!tight && memo[pos][ones] != -1)
            return memo[pos][ones];

        int limit = tight ? s[pos] - '0' : 9;
        long long total = 0;
        for (int d = 0; d <= limit; ++d)
        {
            total += solve(s, pos + 1, ones + (d == 1 ? 1 : 0),
                           tight && d == limit);
        }

        if (!tight)
            memo[pos][ones] = total;
        return total;
    }
};
