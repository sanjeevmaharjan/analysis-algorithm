/**
 * @file best_time_to_buy_and_sell_stock_iv.cpp
 * @brief LeetCode 188: Best Time to Buy and Sell Stock IV.
 *
 * Problem: Best Time to Buy and Sell Stock IV
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iv/
 *
 * You are given an integer array prices where prices[i] is the price of a given stock on the ith day, and an integer k.
 *
 * Find the maximum profit you can achieve. You may complete at most k transactions: i.e. you may buy at most k times and sell at most k times.
 *
 * Note: You may not engage in multiple transactions simultaneously (i.e., you must sell the stock before you buy again).
 *
 *  
 *
 * Example 1:
 *
 * Input: k = 2, prices = [2,4,1]
 * Output: 2
 * Explanation: Buy on day 1 (price = 2) and sell on day 2 (price = 4), profit = 4-2 = 2.
 *
 * Example 2:
 *
 * Input: k = 2, prices = [3,2,6,5,0,3]
 * Output: 7
 * Explanation: Buy on day 2 (price = 2) and sell on day 3 (price = 6), profit = 6-2 = 4. Then buy on day 5 (price = 0) and sell on day 6 (price = 3), profit = 3-0 = 3.
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= k <= 100
 *
 * - 1 <= prices.length <= 1000
 *
 * - 0 <= prices[i] <= 1000
 */

#include <string>
#include <vector>
#include <algorithm>
#include <limits.h>

/**
 * State:     dp[t] after day i (1-based), for t = 1..k transactions:
 *            buy[t]  = best balance holding the share of transaction t,
 *            sell[t] = best profit with t transactions completed.
 *            This is Stock III's four stages generalised to 2k stages.
 * Recurrence: buy[t]  = max(buy[t], sell[t-1] - prices[i])
 *            - keep holding, or start transaction t by buying today,
 *              funded by the profit of the first t-1 transactions.
 *            sell[t] = max(sell[t], buy[t] + prices[i])
 *            - rest, or complete transaction t by selling today.
 * Base case: buy[t] = -inf and sell[t] = 0 before day 1 (sell[0] = 0:
 *            zero transactions, zero profit, funds the first buy).
 * Answer:    sell[k] after the last day. At most k transactions are
 *            allowed, and extra unused transactions change nothing.
 *
 *            Cap: k is capped at n/2, because each transaction needs a
 *            buy day and a later sell day, so more than n/2 transactions
 *            can never be completed - beyond that it is the unlimited
 *            case. The cap keeps the work O(n * min(k, n/2)) instead of
 *            blowing up when k is large relative to n.
 *
 * Example: k = 2, prices = [3, 2, 6, 5, 0, 3]
 *          buy  = [[-3,-3], [-2,-2], [-2,-2], [-2,-1], [0,4], [0,4]]
 *          sell = [[ 0, 0], [ 0, 0], [ 4, 4], [ 4, 4], [4,4], [4,7]]
 *          -> answer sell[2] = 7 (buy 2 sell 6, then buy 0 sell 3).
 */
class Solution
{
public:
    int maxProfit(int k, std::vector<int>& prices)
    {
        int n = (int)prices.size();
        k = std::min(k, n / 2); // more transactions than n/2 is unlimited
        if (k == 0)
            return 0;

        const long long NEG = LLONG_MIN / 4; // -inf: stage not reached yet
        std::vector<long long> buy(k + 1, NEG), sell(k + 1, 0);

        for (int price : prices)
        {
            for (int t = 1; t <= k; ++t)
            {
                // Ascending t is safe: selling and rebuying the same day
                // nets 0, so using today's sell[t-1] cannot inflate buy[t].
                buy[t] = std::max(buy[t], sell[t - 1] - price);
                sell[t] = std::max(sell[t], buy[t] + price);
            }
        }

        return (int)sell[k];
    }
};
