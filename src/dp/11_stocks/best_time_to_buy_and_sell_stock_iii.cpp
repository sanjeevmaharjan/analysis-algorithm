/**
 * @file best_time_to_buy_and_sell_stock_iii.cpp
 * @brief LeetCode 123: Best Time to Buy and Sell Stock III.
 *
 * Problem: Best Time to Buy and Sell Stock III
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iii/
 *
 * You are given an array prices where prices[i] is the price of a given stock on the ith day.
 *
 * Find the maximum profit you can achieve. You may complete at most two transactions.
 *
 * Note: You may not engage in multiple transactions simultaneously (i.e., you must sell the stock before you buy again).
 *
 *  
 *
 * Example 1:
 *
 * Input: prices = [3,3,5,0,0,3,1,4]
 * Output: 6
 * Explanation: Buy on day 4 (price = 0) and sell on day 6 (price = 3), profit = 3-0 = 3.
 * Then buy on day 7 (price = 1) and sell on day 8 (price = 4), profit = 4-1 = 3.
 *
 * Example 2:
 *
 * Input: prices = [1,2,3,4,5]
 * Output: 4
 * Explanation: Buy on day 1 (price = 1) and sell on day 5 (price = 5), profit = 5-1 = 4.
 * Note that you cannot buy on day 1, buy on day 2 and sell them later, as you are engaging multiple transactions at the same time. You must sell before buying again.
 *
 * Example 3:
 *
 * Input: prices = [7,6,4,3,1]
 * Output: 0
 * Explanation: In this case, no transaction is done, i.e. max profit = 0.
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= prices.length <= 105
 *
 * - 0 <= prices[i] <= 105
 */

#include <string>
#include <vector>
#include <algorithm>
#include <limits.h>

/**
 * State:     Four balances after day i (1-based), one per stage of the
 *            at most two transactions:
 *            buy1[i]  = holding the first share,
 *            sell1[i] = first transaction completed,
 *            buy2[i]  = holding the second share,
 *            sell2[i] = second transaction completed.
 * Recurrence: buy1[i]  = max(buy1[i-1], -prices[i])            buy first
 *            sell1[i] = max(sell1[i-1], buy1[i-1] + prices[i]) sell first
 *            buy2[i]  = max(buy2[i-1], sell1[i-1] - prices[i]) buy second
 *            sell2[i] = max(sell2[i-1], buy2[i-1] + prices[i]) sell second
 *            Each stage either rests or takes today's price to move to
 *            the next stage; stages must happen in order, so the second
 *            buy is funded only by the first sale.
 * Base case: buy1[0] = buy2[0] = -inf, sell1[0] = sell2[0] = 0.
 * Answer:    sell2[n] - using fewer than two transactions is allowed,
 *            so it is never worse than sell1[n] or 0.
 *
 * Example: prices = [3, 3, 5, 0, 0, 3, 1, 4]
 *          buy1  = [-3, -3, -3, 0, 0, 0, 0, 0]
 *          sell1 = [ 0,  0,  2, 2, 2, 3, 3, 4]
 *          buy2  = [-3, -3, -3, 2, 2, 2, 2, 2]
 *          sell2 = [ 0,  0,  2, 2, 2, 5, 5, 6]  ->  answer 6
 *          (buy 0 sell 3, then buy 1 sell 4).
 */
class Solution
{
public:
    int maxProfit(std::vector<int>& prices)
    {
        const long long NEG = LLONG_MIN / 4; // -inf: stage not reached yet
        long long buy1 = NEG, sell1 = 0;
        long long buy2 = NEG, sell2 = 0;

        for (int price : prices)
        {
            // In-order updates are safe: chaining stages on the same day
            // (buy then sell, or sell then rebuy) nets 0 extra profit.
            buy1 = std::max(buy1, -(long long)price);
            sell1 = std::max(sell1, buy1 + price);
            buy2 = std::max(buy2, sell1 - price);
            sell2 = std::max(sell2, buy2 + price);
        }

        return (int)sell2;
    }
};
