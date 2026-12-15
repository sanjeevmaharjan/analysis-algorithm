/**
 * @file beautiful_arrangement.cpp
 * @brief LeetCode 526: Beautiful Arrangement.
 *
 * Problem: Beautiful Arrangement
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/beautiful-arrangement/
 *
 * Suppose you have n integers labeled 1 through n. A permutation of those n integers perm (1-indexed) is considered a beautiful arrangement if for every i (1 <= i <= n), either of the following is true:
 *
 * - perm[i] is divisible by i.
 *
 * - i is divisible by perm[i].
 *
 * Given an integer n, return the number of the beautiful arrangements that you can construct.
 *
 *  
 *
 * Example 1:
 *
 * Input: n = 2
 * Output: 2
 * Explanation:
 * The first beautiful arrangement is [1,2]:
 * - perm[1] = 1 is divisible by i = 1
 * - perm[2] = 2 is divisible by i = 2
 * The second beautiful arrangement is [2,1]:
 * - perm[1] = 2 is divisible by i = 1
 * - i = 2 is divisible by perm[2] = 1
 *
 * Example 2:
 *
 * Input: n = 1
 * Output: 1
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= n <= 15
 */

#include <string>
#include <vector>

/**
 * State:     dp[mask] = number of ways to fill the first k positions
 *            (k = popcount(mask)) using exactly the numbers whose bits
 *            are set in mask (bit v-1 set means value v is used).
 * Recurrence: position k+1 is next; try every unused value v with
 *            v % (k+1) == 0 or (k+1) % v == 0 (the beautiful condition
 *            for that position) and add dp[mask] to dp[mask | bit(v)].
 * Base case: dp[0] = 1 (no positions filled, one empty arrangement).
 * Answer:    dp[(1 << n) - 1] - all positions filled, all values used.
 *
 * Example: n = 2
 *          dp[00] = 1
 *          dp[01] = 1 (value 1 at position 1), dp[10] = 1 (value 2 at position 1)
 *          dp[11] = dp[01] + dp[10] = 2  ->  answer 2 ([1,2] and [2,1])
 */
class Solution
{
public:
    int countArrangement(int n)
    {
        std::vector<int> dp(1 << n, 0);
        dp[0] = 1;

        for (int mask = 0; mask < (1 << n); ++mask)
        {
            if (dp[mask] == 0)
                continue;

            int pos = __builtin_popcount((unsigned)mask) + 1; // next position, 1-based
            for (int v = 1; v <= n; ++v)
            {
                if (mask & (1 << (v - 1)))
                    continue; // value already used
                if (v % pos == 0 || pos % v == 0)
                    dp[mask | (1 << (v - 1))] += dp[mask];
            }
        }

        return dp[(1 << n) - 1];
    }
};
