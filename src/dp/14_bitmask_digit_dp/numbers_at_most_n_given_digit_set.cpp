/**
 * @file numbers_at_most_n_given_digit_set.cpp
 * @brief LeetCode 902: Numbers At Most N Given Digit Set.
 *
 * Problem: Numbers At Most N Given Digit Set
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/numbers-at-most-n-given-digit-set/
 *
 * Given an array of digits which is sorted in non-decreasing order. You can write numbers using each digits[i] as many times as we want. For example, if digits = ['1','3','5'], we may write numbers such as '13', '551', and '1351315'.
 *
 * Return the number of positive integers that can be generated that are less than or equal to a given integer n.
 *
 *  
 *
 * Example 1:
 *
 * Input: digits = ["1","3","5","7"], n = 100
 * Output: 20
 * Explanation:
 * The 20 numbers that can be written are:
 * 1, 3, 5, 7, 11, 13, 15, 17, 31, 33, 35, 37, 51, 53, 55, 57, 71, 73, 75, 77.
 *
 * Example 2:
 *
 * Input: digits = ["1","4","9"], n = 1000000000
 * Output: 29523
 * Explanation:
 * We can write 3 one digit numbers, 9 two digit numbers, 27 three digit numbers,
 * 81 four digit numbers, 243 five digit numbers, 729 six digit numbers,
 * 2187 seven digit numbers, 6561 eight digit numbers, and 19683 nine digit numbers.
 * In total, this is 29523 integers that can be written using the digits array.
 *
 * Example 3:
 *
 * Input: digits = ["7"], n = 8
 * Output: 1
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= digits.length <= 9
 *
 * - digits[i].length == 1
 *
 * - digits[i] is a digit from '1' to '9'.
 *
 * - All the values in digits are unique.
 *
 * - digits is sorted in non-decreasing order.
 *
 * - 1 <= n <= 109
 */

#include <string>
#include <vector>
#include <cstring>

/**
 * State:     dp[pos][tight][started] = number of valid completions of
 *            the suffix starting at position pos of n's decimal string.
 *            tight = 1 means the prefix equals n's prefix so far, so
 *            this digit is capped by n's digit; tight = 0 means the
 *            prefix is already smaller and any allowed digit fits.
 *            started = 1 means at least one digit has been placed;
 *            started = 0 means we are still in leading zeros, which
 *            lets shorter numbers be counted too.
 * Recurrence: if not started, skipping this position (staying in
 *            leading zeros) is one option; besides that, try every
 *            digit d from the given set with d <= limit (limit is n's
 *            digit when tight, else 9) and add
 *            dp[pos+1][tight && d == limit][1].
 * Base case: pos == length: count 1 if started (a positive integer was
 *            formed), else 0 (the all-leading-zeros "number" 0).
 * Answer:    dp[0][1][0]. Only tight = 0 states are memoized.
 *
 * Example: digits = ["1","3","5","7"], n = 100
 *          1-digit numbers: 1, 3, 5, 7            -> 4
 *          2-digit numbers: 4 * 4 choices         -> 16
 *          3-digit numbers: first digit must be 1, then the next
 *          digit would have to be <= 0, impossible -> 0
 *          total 4 + 16 + 0 = 20  ->  answer 20
 */
class Solution
{
public:
    int atMostNGivenDigitSet(std::vector<std::string>& digits, int n)
    {
        std::string s = std::to_string(n);
        std::memset(memo, -1, sizeof(memo));
        return (int)solve(digits, s, 0, true, false);
    }

private:
    long long memo[11][2]; // memo[pos][started] for tight = false

    long long solve(const std::vector<std::string> &digits,
                    const std::string &s, int pos, bool tight, bool started)
    {
        if (pos == (int)s.size())
            return started ? 1 : 0;

        if (!tight && memo[pos][started] != -1)
            return memo[pos][started];

        long long total = 0;
        if (!started)
            total += solve(digits, s, pos + 1, false, false); // stay in leading zeros

        int limit = tight ? s[pos] - '0' : 9;
        for (const std::string &ds : digits)
        {
            int d = ds[0] - '0';
            if (d > limit)
                continue;
            total += solve(digits, s, pos + 1, tight && d == limit, true);
        }

        if (!tight)
            memo[pos][started] = total;
        return total;
    }
};
