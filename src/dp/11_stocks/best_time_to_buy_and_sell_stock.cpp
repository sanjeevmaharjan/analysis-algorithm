/**
 * @file best_time_to_buy_and_sell_stock.cpp
 * @brief LeetCode 121: Best Time to Buy and Sell Stock.
 *
 * Problem: Best Time to Buy and Sell Stock
 * Difficulty: Easy
 * URL: https://leetcode.com/problems/best-time-to-buy-and-sell-stock/
 *
 * You are given an array prices where prices[i] is the price of a given stock on the ith day.
 *
 * You want to maximize your profit by choosing a single day to buy one stock and choosing a different day in the future to sell that stock.
 *
 * Return the maximum profit you can achieve from this transaction. If you cannot achieve any profit, return 0.
 *
 *  
 *
 * Example 1:
 *
 * Input: prices = [7,1,5,3,6,4]
 * Output: 5
 * Explanation: Buy on day 2 (price = 1) and sell on day 5 (price = 6), profit = 6-1 = 5.
 * Note that buying on day 2 and selling on day 1 is not allowed because you must buy before you sell.
 *
 * Example 2:
 *
 * Input: prices = [7,6,4,3,1]
 * Output: 0
 * Explanation: In this case, no transactions are done and the max profit = 0.
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= prices.length <= 105
 *
 * - 0 <= prices[i] <= 104
 */

#include <string>
#include <vector>
#include <algorithm>
#include <limits.h>

/**
 * State:     hold[i] = best balance after day i (1-based) holding the share,
 *            bought once and not yet sold; cash[i] = best profit after
 *            day i having completed the single transaction (or none).
 * Recurrence: hold[i] = max(hold[i-1], -prices[i])
 *            - keep holding, or buy today (the only buy, so balance is
 *              just -price).
 *            cash[i] = max(cash[i-1], hold[i-1] + prices[i])
 *            - stay out, or sell today the share bought on an earlier day.
 * Base case: hold[0] = -inf (nothing bought before day 1), cash[0] = 0.
 * Answer:    cash[n] - never buying keeps it at 0, so no profit returns 0.
 *
 * Example: prices = [7, 1, 5, 3, 6, 4]
 *          hold = [-7, -1, -1, -1, -1, -1]
 *          cash = [ 0,  0,  4,  4,  5,  5]  ->  answer 5
 *          (buy day 2 at 1, sell day 5 at 6).
 */
class Solution
{
public:
    int maxProfit(std::vector<int>& prices)
    {
        long long hold = LLONG_MIN / 4; // -inf: no share bought yet
        long long cash = 0;             // no transaction done

        for (int price : prices)
        {
            long long newHold = std::max(hold, -(long long)price);
            long long newCash = std::max(cash, hold + price);
            hold = newHold;
            cash = newCash;
        }

        return (int)cash;
    }
};
