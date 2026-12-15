/**
 * @file coin_change.cpp
 * @brief LeetCode 322: Coin Change.
 *
 * Problem: Coin Change
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/coin-change/
 *
 * You are given an integer array coins representing coins of different denominations and an integer amount representing a total amount of money.
 *
 * Return the fewest number of coins that you need to make up that amount. If that amount of money cannot be made up by any combination of the coins, return -1.
 *
 * You may assume that you have an infinite number of each kind of coin.
 *
 *  
 *
 * Example 1:
 *
 * Input: coins = [1,2,5], amount = 11
 * Output: 3
 * Explanation: 11 = 5 + 5 + 1
 *
 * Example 2:
 *
 * Input: coins = [2], amount = 3
 * Output: -1
 *
 * Example 3:
 *
 * Input: coins = [1], amount = 0
 * Output: 0
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= coins.length <= 12
 *
 * - 1 <= coins[i] <= 231 - 1
 *
 * - 0 <= amount <= 104
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * State:     dp[a] = fewest coins that make amount a
 *            (a from 0 to amount).
 * Recurrence: dp[a] = 1 + min(dp[a - c]) over every coin c <= a:
 *            the last coin used is some c, and before it we made
 *            a - c as cheaply as possible. Amounts are filled
 *            ASCENDING, so dp[a - c] is already final and may itself
 *            end with coin c - that reuse is exactly what unbounded
 *            (infinite coins) means. Descending would allow each
 *            denomination only once, the 0/1 knapsack rule.
 * Base case: dp[0] = 0 (no coins make amount 0). Unreachable amounts
 *            keep the sentinel amount + 1, more coins than any real
 *            answer (all 1-coins would need only amount coins), so
 *            dp[a - c] + 1 can never overflow or fake a real value.
 * Answer:    dp[amount], or -1 if it still holds the sentinel.
 *
 * Example: coins = [1, 2, 5], amount = 11.
 *          dp = [0, 1, 1, 2, 2, 1, 2, 2, 3, 3, 2, 3]
 *          for a = 0..11, so dp[11] = 3 (5 + 5 + 1) -> answer 3.
 */
class Solution
{
public:
    int coinChange(std::vector<int>& coins, int amount)
    {
        int unreachable = amount + 1; // sentinel, see docstring
        std::vector<int> dp(amount + 1, unreachable);
        dp[0] = 0;

        // Ascending: coins may be reused without limit.
        for (int a = 1; a <= amount; ++a)
        {
            for (int c : coins)
            {
                if (c <= a)
                    dp[a] = std::min(dp[a], dp[a - c] + 1);
            }
        }

        return dp[amount] == unreachable ? -1 : dp[amount];
    }
};
