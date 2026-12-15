/**
 * @file coin_change_ii.cpp
 * @brief LeetCode 518: Coin Change II.
 *
 * Problem: Coin Change II
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/coin-change-ii/
 *
 * You are given an integer array coins representing coins of different denominations and an integer amount representing a total amount of money.
 *
 * Return the number of combinations that make up that amount. If that amount of money cannot be made up by any combination of the coins, return 0.
 *
 * You may assume that you have an infinite number of each kind of coin.
 *
 * The final answer is guaranteed to fit into a signed 32-bit integer.
 *
 *  
 *
 * Example 1:
 *
 * Input: amount = 5, coins = [1,2,5]
 * Output: 4
 * Explanation: there are four ways to make up the amount:
 * 5=5
 * 5=2+2+1
 * 5=2+1+1+1
 * 5=1+1+1+1+1
 *
 * Example 2:
 *
 * Input: amount = 3, coins = [2]
 * Output: 0
 * Explanation: the amount of 3 cannot be made up just with coins of 2.
 *
 * Example 3:
 *
 * Input: amount = 10, coins = [10]
 * Output: 1
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= coins.length <= 300
 *
 * - 1 <= coins[i] <= 5000
 *
 * - All the values of coins are unique.
 *
 * - 0 <= amount <= 5000
 */

#include <string>
#include <vector>

/**
 * State:     dp[a] = number of combinations (order does not matter)
 *            that make amount a using the coins considered so far
 *            (a from 0 to amount).
 * Recurrence: process one denomination c at a time (coin outer loop).
 *            For amount a, combinations either use no c, counted
 *            already in dp[a], or use at least one c, counted by
 *            dp[a - c] - remove one c and the rest is any combination
 *            of a - c that may still use c. So dp[a] += dp[a - c],
 *            with a ASCENDING so dp[a - c] already includes this
 *            round's c, allowing unlimited reuse of c.
 *            The coin-outer order is what makes these combinations:
 *            each denomination is introduced once, so 2 + 1 and 1 + 2
 *            are never counted as different. (Amount outer, coin
 *            inner would count permutations instead - see
 *            combination_sum_iv.cpp.)
 * Base case: dp[0] = 1 (one way to make 0: use no coins), rest 0.
 * Answer:    dp[amount] after every coin has been processed.
 *
 * Example: amount = 5, coins = [1, 2, 5].
 *          dp starts [1, 0, 0, 0, 0, 0];
 *          after coin 1: [1, 1, 1, 1, 1, 1];
 *          after coin 2: [1, 1, 2, 2, 3, 3];
 *          after coin 5: [1, 1, 2, 2, 3, 4].
 *          dp[5] = 4 -> answer 4.
 */
class Solution
{
public:
    int change(int amount, std::vector<int>& coins)
    {
        std::vector<int> dp(amount + 1, 0);
        dp[0] = 1; // one way to make 0: use no coins

        for (int c : coins) // coin OUTER: counts combinations
        {
            // Ascending: coin c may be reused without limit.
            for (int a = c; a <= amount; ++a)
            {
                dp[a] += dp[a - c];
            }
        }

        return dp[amount];
    }
};
