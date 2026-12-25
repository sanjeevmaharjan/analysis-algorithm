/**
 * @file best_time_to_buy_and_sell_stock_with_cooldown.cpp
 * @brief LeetCode 309: Best Time to Buy and Sell Stock with Cooldown.
 *
 * Problem: Best Time to Buy and Sell Stock with Cooldown
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/best-time-to-buy-and-sell-stock-with-cooldown/
 *
 * You are given an array prices where prices[i] is the price of a given stock on the ith day.
 *
 * Find the maximum profit you can achieve. You may complete as many transactions as you like (i.e., buy one and sell one share of the stock multiple times) with the following restrictions:
 *
 * - After you sell your stock, you cannot buy stock on the next day (i.e., cooldown one day).
 *
 * Note: You may not engage in multiple transactions simultaneously (i.e., you must sell the stock before you buy again).
 *
 *  
 *
 * Example 1:
 *
 * Input: prices = [1,2,3,0,2]
 * Output: 3
 * Explanation: transactions = [buy, sell, cooldown, buy, sell]
 *
 * Example 2:
 *
 * Input: prices = [1]
 * Output: 0
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= prices.length <= 5000
 *
 * - 0 <= prices[i] <= 1000
 */

#include <string>
#include <vector>
#include <algorithm>
#include <limits.h>

/**
 * State:     Three balances after day i (1-based):
 *            hold[i] = holding one share,
 *            sold[i] = sold today, so tomorrow is a cooldown day,
 *            rest[i] = holding nothing and free to buy tomorrow
 *                      (rested at least one day since any sale).
 * Recurrence: hold[i] = max(hold[i-1], rest[i-1] - prices[i])
 *            - keep holding, or buy today - only from rest, never the
 *              day after a sale, which enforces the cooldown.
 *            sold[i] = hold[i-1] + prices[i]
 *            - sell the held share today.
 *            rest[i] = max(rest[i-1], sold[i-1])
 *            - keep resting, or finish the cooldown from yesterday's sale.
 * Base case: hold[0] = sold[0] = -inf, rest[0] = 0 (free to buy day 1).
 * Answer:    max(sold[n], rest[n]) - end holding nothing.
 *
 * Example: prices = [1, 2, 3, 0, 2]
 *          hold = [-1, -1, -1, 1, 1]
 *          sold = [-inf, 1, 2, -1, 3]
 *          rest = [0, 0, 1, 2, 2]  ->  answer max(3, 2) = 3
 *          (buy 1, sell 2, cooldown, buy 0, sell 2).
 */
class Solution
{
public:
    int maxProfit(std::vector<int>& prices)
    {
        const long long NEG = LLONG_MIN / 4; // -inf: state not reachable yet
        long long hold = NEG; // holding a share
        long long sold = NEG; // sold today, cooldown tomorrow
        long long rest = 0;   // free to buy

        for (int price : prices)
        {
            long long newHold = std::max(hold, rest - price);
            long long newSold = hold + price;
            long long newRest = std::max(rest, sold);
            hold = newHold;
            sold = newSold;
            rest = newRest;
        }

        return (int)std::max(sold, rest);
    }
};
